#include "libcocoa/appkit/open_panel.h"

id NSOpenPanel_openPanel(void) {
    return ((id (*)(id, SEL))objc_msgSend)((id)objc_getClass("NSOpenPanel"), sel_registerName("openPanel"));
}

void NSOpenPanel_setCanChooseFiles(id panel, BOOL allowed) {
    ((void (*)(id, SEL, BOOL))objc_msgSend)(panel, sel_registerName("setCanChooseFiles:"), allowed);
}

void NSOpenPanel_setCanChooseDirectories(id panel, BOOL allowed) {
    ((void (*)(id, SEL, BOOL))objc_msgSend)(panel, sel_registerName("setCanChooseDirectories:"), allowed);
}

void NSOpenPanel_setAllowsMultipleSelection(id panel, BOOL allowed) {
    ((void (*)(id, SEL, BOOL))objc_msgSend)(panel, sel_registerName("setAllowsMultipleSelection:"), allowed);
}
