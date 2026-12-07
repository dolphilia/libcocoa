#include "libcocoa/popup_button.h"
#include "libcocoa/appkit/menu.h"
#include "libcocoa/common/objc_utils.h"
#include "control_action.h"

#include <limits.h>

static bool is_popup_button(libcocoa_ref button)
{
    return ((BOOL (*)(id, SEL, Class))objc_msgSend)(
        (id)button, sel_registerName("isKindOfClass:"), objc_getClass("NSPopUpButton"));
}

libcocoa_ref libcocoa_popup_button_create(const char *const *titles, size_t count)
{
    if ((!titles && count) || count > LONG_MAX) {
        return NULL;
    }
    id button = ((id (*)(Class, SEL))objc_msgSend)(objc_getClass("NSPopUpButton"), sel_registerName("alloc"));
    button = ((id (*)(id, SEL, CGRect, BOOL))objc_msgSend)(button, sel_registerName("initWithFrame:pullsDown:"),
        CGRectZero, NO);
    if (!button) {
        return NULL;
    }

    id menu = ((id (*)(id, SEL))objc_msgSend)(button, sel_registerName("menu"));
    ((void (*)(id, SEL, BOOL))objc_msgSend)(button, sel_registerName("setAutoenablesItems:"), NO);
    for (size_t index = 0; index < count; ++index) {
        id title = titles[index] ? NSString_stringWithUTF8String(titles[index]) : nil;
        id item = title ? NSMenuItem_initWithTitle(NSMenuItem_alloc(), title, NULL, (id)CFSTR("")) : nil;
        if (!item) {
            ObjC_release(button);
            return NULL;
        }
        NSMenu_addItem(menu, item);
        ObjC_release(item);
    }
    if (count > 0) {
        libcocoa_popup_button_select((libcocoa_ref)button, 0);
    }
    return (libcocoa_ref)button;
}

ptrdiff_t libcocoa_popup_button_selected_index(libcocoa_ref button)
{
    return button ? ((NSInteger (*)(id, SEL))objc_msgSend)((id)button, sel_registerName("indexOfSelectedItem")) : -1;
}

const char *libcocoa_popup_button_selected_title(libcocoa_ref button)
{
    id title = ((id (*)(id, SEL))objc_msgSend)((id)button, sel_registerName("titleOfSelectedItem"));
    return NSString_UTF8String(title);
}

bool libcocoa_popup_button_select(libcocoa_ref button, ptrdiff_t index)
{
    if (!button || index < -1) {
        return false;
    }
    NSInteger count = ((NSInteger (*)(id, SEL))objc_msgSend)((id)button, sel_registerName("numberOfItems"));
    if (index >= count) {
        return false;
    }
    if (index == -1) {
        ((void (*)(id, SEL, id))objc_msgSend)((id)button, sel_registerName("selectItem:"), nil);
    } else {
        ((void (*)(id, SEL, NSInteger))objc_msgSend)((id)button, sel_registerName("selectItemAtIndex:"), index);
    }
    return true;
}

bool libcocoa_popup_button_set_item_enabled(libcocoa_ref button, size_t index, bool enabled)
{
    id native = (id)button;
    if (!is_popup_button(button)) return false;
    NSInteger count = ((NSInteger (*)(id, SEL))objc_msgSend)(native, sel_registerName("numberOfItems"));
    if (index >= (size_t)count) return false;
    id item = ((id (*)(id, SEL, NSInteger))objc_msgSend)(native, sel_registerName("itemAtIndex:"), (NSInteger)index);
    ((void (*)(id, SEL, BOOL))objc_msgSend)(item, sel_registerName("setEnabled:"), enabled);
    return true;
}

bool libcocoa_popup_button_set_callback(libcocoa_ref button, libcocoa_callback callback, void *context)
{
    return is_popup_button(button) && libcocoa_control_bind_action(button, callback, context);
}
