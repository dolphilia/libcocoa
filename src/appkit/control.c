#include "libcocoa/appkit/control.h"

void NSControl_setStringValue(id control, id value) {
    ((void (*)(id, SEL, id))objc_msgSend)(control, sel_registerName("setStringValue:"), value);
}

id NSControl_stringValue(id control) {
    return ((id (*)(id, SEL))objc_msgSend)(control, sel_registerName("stringValue"));
}
