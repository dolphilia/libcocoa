#include "libcocoa/appkit/application.h"
#include "libcocoa/appkit/window.h"
#include "libcocoa/common/objc_utils.h"

typedef void (*LifecycleCallback)(id sender, void* context);

typedef struct {
    LifecycleCallback callback;
    void* context;
} LifecycleRegistration;

static char lifecycleDelegateKey;

static void notifyLifecycleCallback(id delegate, SEL command, id notification) {
    (void)command;
    // The callback may remove or replace its registration while it runs.
    LifecycleRegistration registration = *(LifecycleRegistration*)object_getIndexedIvars(delegate);
    if (registration.callback != NULL) {
        id sender = ((id (*)(id, SEL))objc_msgSend)(notification, ObjC_selRegisterName("object"));
        registration.callback(sender, registration.context);
    }
}

static Class getLifecycleDelegateClass(void) {
    // Registration and AppKit callbacks run on the main thread.
    static Class delegateClass;
    if (delegateClass != Nil) {
        return delegateClass;
    }

    Class cls = ObjC_allocateClassPair(ObjC_getClass("NSObject"), "LibcocoaLifecycleDelegate", 0);
    if (cls == Nil) {
        return Nil;
    }

    if (!class_addMethod(cls, ObjC_selRegisterName("applicationDidFinishLaunching:"), (IMP)notifyLifecycleCallback, "v@:@") ||
        !class_addMethod(cls, ObjC_selRegisterName("windowWillClose:"), (IMP)notifyLifecycleCallback, "v@:@")) {
        objc_disposeClassPair(cls);
        return Nil;
    }

    ObjC_registerClassPair(cls);
    delegateClass = cls;
    return delegateClass;
}

static BOOL setLifecycleCallback(id owner, LifecycleCallback callback, void* context) {
    if (owner == nil) {
        return NO;
    }

    id delegate = objc_getAssociatedObject(owner, &lifecycleDelegateKey);
    id currentDelegate = ((id (*)(id, SEL))objc_msgSend)(owner, ObjC_selRegisterName("delegate"));
    SEL setDelegate = ObjC_selRegisterName("setDelegate:");

    if (callback == NULL) {
        if (delegate != nil) {
            LifecycleRegistration* registration = object_getIndexedIvars(delegate);
            *registration = (LifecycleRegistration){0};
            if (currentDelegate == delegate) {
                ((void (*)(id, SEL, id))objc_msgSend)(owner, setDelegate, nil);
            }
            objc_setAssociatedObject(owner, &lifecycleDelegateKey, nil, OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        }
        return YES;
    }

    if (currentDelegate != nil && currentDelegate != delegate) {
        return NO;
    }

    if (delegate == nil) {
        delegate = class_createInstance(getLifecycleDelegateClass(), sizeof(LifecycleRegistration));
        if (delegate == nil) {
            return NO;
        }
        // AppKit holds the delegate weakly. The app or window owns this reference.
        objc_setAssociatedObject(owner, &lifecycleDelegateKey, delegate, OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        ObjC_release(delegate);
    }

    LifecycleRegistration* registration = object_getIndexedIvars(delegate);
    *registration = (LifecycleRegistration){callback, context};
    if (currentDelegate != delegate) {
        ((void (*)(id, SEL, id))objc_msgSend)(owner, setDelegate, delegate);
    }
    return YES;
}

BOOL NSApplication_setDidFinishLaunchingCallback(id app, NSApplicationDidFinishLaunchingCallback callback, void* context) {
    return setLifecycleCallback(app, callback, context);
}

BOOL NSWindow_setWillCloseCallback(id window, NSWindowWillCloseCallback callback, void* context) {
    return setLifecycleCallback(window, callback, context);
}
