#include <libcocoa/libcocoa.h>
#include <stdio.h>
#include <stdlib.h>

static id input;

static void printInput(id self, SEL command, id sender) {
    (void)self;
    (void)command;
    (void)sender;
    const char* text = NSString_UTF8String(NSControl_stringValue(input));
    if (text != NULL) {
        printf("Input: %s\n", text);
        fflush(stdout);
    }
}

int main(void) {
    id pool = NSAutoreleasePool_new();
    id app = NSApplication_sharedApplication();
    NSApplication_setActivationPolicy(app, NSApplicationActivationPolicyRegular);
    id menu = NSMenu_createApplicationMenu("Text Input");
    NSApplication_setMainMenu(app, menu);
    ObjC_release(menu);
    NSApplication_finishLaunching(app);

    id label = NSTextField_labelWithString(NSString_stringWithUTF8String("Enter text"));
    input = NSTextField_textFieldWithString(NSString_stringWithUTF8String(""));
    if (label == nil || input == nil) {
        fputs("The text controls require macOS 10.12 or later.\n", stderr);
        NSAutoreleasePool_drain(pool);
        return EXIT_FAILURE;
    }

    id window = NSWindow_initWithContentRect(NSWindow_alloc(), CGRectMake(300, 300, 340, 126),
        NSWindowStyleMaskTitled | NSWindowStyleMaskClosable, NSBackingStoreBuffered, NO);
    NSWindow_setTitle(window, NSString_stringWithUTF8String("Text Input"));
    id content = NSWindow_contentView(window);
    NSView_setFrame(label, CGRectMake(20, 88, 300, 20));
    NSView_setFrame(input, CGRectMake(20, 56, 300, 24));
    NSView_addSubview(content, label);
    NSView_addSubview(content, input);

    id button = NSButton_initWithFrame(NSButton_alloc(), CGRectMake(20, 14, 100, 32));
    NSButton_setTitle(button, NSString_stringWithUTF8String("Print"));
    NSButton_setBezelStyle(button, NSBezelStyleRounded);
    Class targetClass = ObjC_allocateClassPair(ObjC_getClass("NSObject"), "LibcocoaTextInputTarget", 0);
    SEL action = ObjC_selRegisterName("printInput:");
    ObjC_classAddMethod(targetClass, action, (IMP)printInput, "v@:@");
    ObjC_registerClassPair(targetClass);
    id target = ((id (*)(id, SEL))objc_msgSend)((id)targetClass, ObjC_selRegisterName("new"));
    NSButton_setTarget(button, target);
    NSButton_setAction(button, action);
    NSView_addSubview(content, button);
    ObjC_release(button);

    NSWindow_makeKeyAndOrderFront(window, nil);
    NSApplication_activateIgnoringOtherApps(app, YES);
    NSApplication_run(app);
    ObjC_release(target);
    NSAutoreleasePool_drain(pool);
    return EXIT_SUCCESS;
}
