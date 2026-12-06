#include "libcocoa/appkit/text_field.h"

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
