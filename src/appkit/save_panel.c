#include "libcocoa/appkit/save_panel.h"

id NSSavePanel_savePanel(void) {
    return ((id (*)(id, SEL))objc_msgSend)((id)objc_getClass("NSSavePanel"), sel_registerName("savePanel"));
}

void NSSavePanel_setNameFieldStringValue(id panel, id name) {
    ((void (*)(id, SEL, id))objc_msgSend)(panel, sel_registerName("setNameFieldStringValue:"), name);
}

id NSSavePanel_nameFieldStringValue(id panel) {
    return ((id (*)(id, SEL))objc_msgSend)(panel, sel_registerName("nameFieldStringValue"));
}

void NSSavePanel_setDirectoryURL(id panel, id url) {
    ((void (*)(id, SEL, id))objc_msgSend)(panel, sel_registerName("setDirectoryURL:"), url);
}

NSModalResponse NSSavePanel_runModal(id panel) {
    return ((NSModalResponse (*)(id, SEL))objc_msgSend)(panel, sel_registerName("runModal"));
}

id NSSavePanel_URL(id panel) {
    return ((id (*)(id, SEL))objc_msgSend)(panel, sel_registerName("URL"));
}
