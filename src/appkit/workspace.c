#include "libcocoa/workspace.h"
#include "libcocoa/common/types.h"

bool libcocoa_workspace_open_url(libcocoa_ref url)
{
    if (url == NULL ||
        ((id (*)(id, SEL))objc_msgSend)((id)url, sel_registerName("scheme")) == nil) {
        return false;
    }
    Class cls = objc_getClass("NSWorkspace");
    id workspace = ((id (*)(Class, SEL))objc_msgSend)(cls, sel_registerName("sharedWorkspace"));
    return ((BOOL (*)(id, SEL, id))objc_msgSend)(workspace, sel_registerName("openURL:"), (id)url);
}
