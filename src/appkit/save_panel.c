#include "libcocoa/appkit/save_panel.h"

void NSSavePanel_setDirectoryURL(id panel, id url) {
    ((void (*)(id, SEL, id))objc_msgSend)(panel, sel_registerName("setDirectoryURL:"), url);
}

NSModalResponse NSSavePanel_runModal(id panel) {
    return ((NSModalResponse (*)(id, SEL))objc_msgSend)(panel, sel_registerName("runModal"));
}

id NSSavePanel_URL(id panel) {
    return ((id (*)(id, SEL))objc_msgSend)(panel, sel_registerName("URL"));
}
