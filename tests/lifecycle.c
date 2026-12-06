#include <libcocoa/libcocoa.h>

#include <stdio.h>
#include <stdlib.h>

#define CHECK(condition) do { \
    if (!(condition)) { \
        fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #condition); \
        return EXIT_FAILURE; \
    } \
} while (0)

typedef struct {
    id sender;
    unsigned calls;
    BOOL removed;
} CallbackRecord;

static void recordCallback(id sender, void* context) {
    CallbackRecord* record = context;
    record->sender = sender;
    ++record->calls;
}

static void recordLaunchAndRemove(id app, void* context) {
    CallbackRecord* record = context;
    recordCallback(app, context);
    record->removed = NSApplication_setDidFinishLaunchingCallback(app, NULL, NULL);
}

static void postLaunchNotification(id app) {
    // Dispatch through the delegate even in sessions without a desktop launch.
    Class notificationCenter = ObjC_getClass("NSNotificationCenter");
    id center = ((id (*)(id, SEL))objc_msgSend)((id)notificationCenter, ObjC_selRegisterName("defaultCenter"));
    id name = NSString_stringWithUTF8String("NSApplicationDidFinishLaunchingNotification");
    SEL post = ObjC_selRegisterName("postNotificationName:object:");
    ((void (*)(id, SEL, id, id))objc_msgSend)(center, post, name, app);
}

static id createWindow(void) {
    id window = NSWindow_initWithContentRect(NSWindow_alloc(), CGRectMake(0, 0, 200, 120),
        NSWindowStyleMaskTitled | NSWindowStyleMaskClosable, NSBackingStoreBuffered, NO);
    ((void (*)(id, SEL, BOOL))objc_msgSend)(window, ObjC_selRegisterName("setReleasedWhenClosed:"), NO);
    return window;
}

int main(void) {
    id pool = NSAutoreleasePool_new();
    CHECK(pool != nil);
    id app = NSApplication_sharedApplication();
    CHECK(app != nil);
    CHECK(!NSApplication_setDidFinishLaunchingCallback(nil, recordCallback, NULL));
    CHECK(!NSWindow_setWillCloseCallback(nil, recordCallback, NULL));

    CallbackRecord launch = {0};
    id registrationPool = NSAutoreleasePool_new();
    CHECK(NSApplication_setDidFinishLaunchingCallback(app, recordCallback, &launch));
    NSAutoreleasePool_drain(registrationPool);
    postLaunchNotification(app);
    CHECK(launch.calls == 1 && launch.sender == app);

    CallbackRecord replacement = {0};
    CHECK(NSApplication_setDidFinishLaunchingCallback(app, recordLaunchAndRemove, &replacement));
    postLaunchNotification(app);
    postLaunchNotification(app);
    CHECK(launch.calls == 1);
    CHECK(replacement.calls == 1 && replacement.sender == app && replacement.removed);

    id external = ((id (*)(id, SEL))objc_msgSend)((id)ObjC_getClass("NSObject"), ObjC_selRegisterName("new"));
    CHECK(external != nil);
    CHECK(NSApplication_setDidFinishLaunchingCallback(app, recordCallback, &launch));
    SEL setDelegate = ObjC_selRegisterName("setDelegate:");
    ((void (*)(id, SEL, id))objc_msgSend)(app, setDelegate, external);
    CHECK(!NSApplication_setDidFinishLaunchingCallback(app, recordCallback, &launch));
    CHECK(NSApplication_setDidFinishLaunchingCallback(app, NULL, NULL));
    CHECK(((id (*)(id, SEL))objc_msgSend)(app, ObjC_selRegisterName("delegate")) == external);
    postLaunchNotification(app);
    CHECK(launch.calls == 1);
    ((void (*)(id, SEL, id))objc_msgSend)(app, setDelegate, nil);
    ObjC_release(external);

    id firstWindow = createWindow();
    id secondWindow = createWindow();
    CHECK(firstWindow != nil && secondWindow != nil);
    CallbackRecord firstClose = {0};
    CallbackRecord secondClose = {0};
    CHECK(NSWindow_setWillCloseCallback(firstWindow, recordCallback, &firstClose));
    CHECK(NSWindow_setWillCloseCallback(secondWindow, recordCallback, &secondClose));
    NSWindow_close(firstWindow);
    CHECK(firstClose.calls == 1 && firstClose.sender == firstWindow);
    CHECK(secondClose.calls == 0);
    CHECK(NSWindow_setWillCloseCallback(secondWindow, NULL, NULL));
    NSWindow_close(secondWindow);
    CHECK(secondClose.calls == 0);
    CHECK(NSWindow_setWillCloseCallback(firstWindow, NULL, NULL));

    ObjC_release(secondWindow);
    ObjC_release(firstWindow);
    NSAutoreleasePool_drain(pool);
    return EXIT_SUCCESS;
}
