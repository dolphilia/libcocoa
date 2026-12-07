#include "libcocoa/appkit/text_field.h"
#include "libcocoa/appkit/control.h"
#include "libcocoa/entry.h"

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
