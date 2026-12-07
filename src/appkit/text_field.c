#include "libcocoa/appkit/text_field.h"
#include "libcocoa/appkit/control.h"
#include "libcocoa/entry.h"
#include "control_action.h"
#include "text_observer.h"

extern id const NSControlTextDidChangeNotification;
static char change_key;

static bool is_entry(libcocoa_ref field)
{
    id native = (id)field;
    BOOL (*kind)(id, SEL, Class) = (BOOL (*)(id, SEL, Class))objc_msgSend;
    SEL check = sel_registerName("isKindOfClass:");
    return kind(native, check, objc_getClass("NSTextField")) &&
        !kind(native, check, objc_getClass("NSSecureTextField")) &&
        !kind(native, check, objc_getClass("NSSearchField"));
}

libcocoa_ref libcocoa_entry_copy_text(libcocoa_ref field)
{
    if (!is_entry(field)) return NULL;
    id native = (id)field;
    id (*get)(id, SEL) = (id (*)(id, SEL))objc_msgSend;
    id editor = get(native, sel_registerName("currentEditor"));
    id text = editor ? get(editor, sel_registerName("string")) : NSControl_stringValue(native);
    return (libcocoa_ref)get(text, sel_registerName("copy"));
}

bool libcocoa_entry_set_text(libcocoa_ref field, const char *text)
{
    if (!is_entry(field) || !text) return false;
    libcocoa_ref string = libcocoa_string_from_utf8(text);
    if (!string) return false;
    NSControl_setStringValue((id)field, (id)string);
    return true;
}

bool libcocoa_entry_set_change_callback(libcocoa_ref field, libcocoa_callback callback, void *context)
{
    return is_entry(field) &&
        libcocoa_text_set_observer(field, &change_key, NSControlTextDidChangeNotification, callback, context);
}

bool libcocoa_entry_set_submit_callback(libcocoa_ref field, libcocoa_callback callback, void *context)
{
    if (!is_entry(field) || !libcocoa_control_bind_action(field, callback, context)) return false;
    if (callback) {
        id cell = ((id (*)(id, SEL))objc_msgSend)((id)field, sel_registerName("cell"));
        ((void (*)(id, SEL, BOOL))objc_msgSend)(cell, sel_registerName("setSendsActionOnEndEditing:"), NO);
    }
    return true;
}

bool libcocoa_entry_set_read_only(libcocoa_ref field, bool read_only)
{
    if (!is_entry(field)) return false;
    id native = (id)field;
    id (*get)(id, SEL) = (id (*)(id, SEL))objc_msgSend;
    if (read_only && get(native, sel_registerName("currentEditor"))) {
        id window = get(native, sel_registerName("window"));
        BOOL resigned = ((BOOL (*)(id, SEL, id))objc_msgSend)(window, sel_registerName("makeFirstResponder:"), nil);
        if (!resigned) return false;
    }
    void (*set_flag)(id, SEL, BOOL) = (void (*)(id, SEL, BOOL))objc_msgSend;
    set_flag(native, sel_registerName("setEditable:"), !read_only);
    set_flag(native, sel_registerName("setSelectable:"), YES);
    return true;
}

bool libcocoa_entry_set_placeholder(libcocoa_ref field, const char *placeholder)
{
    SEL setter = sel_registerName("setPlaceholderString:");
    if (!is_entry(field) || !class_getInstanceMethod(objc_getClass("NSTextField"), setter)) return false;
    libcocoa_ref string = placeholder ? libcocoa_string_from_utf8(placeholder) : NULL;
    if (placeholder && !string) return false;
    ((void (*)(id, SEL, id))objc_msgSend)((id)field, setter, (id)string);
    return true;
}

static id createTextField(SEL selector, id value) {
    id cls = (id)objc_getClass("NSTextField");
    SEL responds = sel_registerName("respondsToSelector:");
    if (!((BOOL (*)(id, SEL, SEL))objc_msgSend)(cls, responds, selector)) {
        return nil;
    }
    return ((id (*)(id, SEL, id))objc_msgSend)(cls, selector, value);
}

id NSTextField_labelWithString(id value) {
    return createTextField(sel_registerName("labelWithString:"), value);
}

id NSTextField_textFieldWithString(id value) {
    return createTextField(sel_registerName("textFieldWithString:"), value);
}
