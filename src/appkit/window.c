#include "libcocoa/appkit/window.h"
#include "libcocoa/windows.h"
#include "libcocoa/common/objc_utils.h"

static bool frame_name_in_use(id window, libcocoa_ref name) {
    id app = ((id (*)(Class, SEL))objc_msgSend)(objc_getClass("NSApplication"), sel_registerName("sharedApplication"));
    libcocoa_ref windows = (libcocoa_ref)((id (*)(id, SEL))objc_msgSend)(app, sel_registerName("windows"));
    size_t count = libcocoa_array_count(windows);
    SEL autosave_name = sel_registerName("frameAutosaveName");
    for (size_t index = 0; index < count; ++index) {
        id existing = (id)libcocoa_array_at(windows, index);
        if (existing != window) {
            libcocoa_ref current = (libcocoa_ref)((id (*)(id, SEL))objc_msgSend)(existing, autosave_name);
            if (libcocoa_string_equal(current, name)) {
                return true;
            }
        }
    }
    return false;
}

bool libcocoa_window_set_frame_autosave_name(libcocoa_ref window, const char *name) {
    id native = (id)window;
    if (!((BOOL (*)(id, SEL, Class))objc_msgSend)(native, sel_registerName("isKindOfClass:"),
        objc_getClass("NSWindow"))) {
        return false;
    }
    id value = name && *name ? NSString_stringWithUTF8String(name) : (id)CFSTR("");
    if (!value || (name && *name && frame_name_in_use(native, (libcocoa_ref)value))) {
        return false;
    }
    return ((BOOL (*)(id, SEL, id))objc_msgSend)(native, sel_registerName("setFrameAutosaveName:"), value);
}

id NSWindow_alloc(void) {
    id windowClass = (id)objc_getClass("NSWindow");
    return ((id (*)(id, SEL))objc_msgSend)(windowClass, sel_registerName("alloc"));
}

id NSWindow_initWithContentRect(id window, CGRect contentRect, NSUInteger styleMask, NSInteger backing, BOOL defer) {
    return ((id (*)(id, SEL, CGRect, NSUInteger, NSUInteger, BOOL))objc_msgSend)(window, sel_registerName("initWithContentRect:styleMask:backing:defer:"), contentRect, styleMask, (NSUInteger)backing, defer);
}

void NSWindow_setTitle(id window, id title) {
    ((void (*)(id, SEL, id))objc_msgSend)(window, sel_registerName("setTitle:"), title);
}

void NSWindow_makeKeyAndOrderFront(id window, id sender) {
    ((void (*)(id, SEL, id))objc_msgSend)(window, sel_registerName("makeKeyAndOrderFront:"), sender);
}

void NSWindow_close(id window) {
    ((void (*)(id, SEL))objc_msgSend)(window, sel_registerName("close"));
}

id NSWindow_contentView(id window) {
    return ((id (*)(id, SEL))objc_msgSend)(window, sel_registerName("contentView"));
}
