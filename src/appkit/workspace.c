#include "libcocoa/workspace.h"
#include "libcocoa/common/types.h"

static bool has_scheme(libcocoa_ref url)
{
    return url && ((id (*)(id, SEL))objc_msgSend)((id)url, sel_registerName("scheme"));
}

static id shared_workspace(void)
{
    Class cls = objc_getClass("NSWorkspace");
    return ((id (*)(Class, SEL))objc_msgSend)(cls, sel_registerName("sharedWorkspace"));
}

bool libcocoa_workspace_open_url(libcocoa_ref url)
{
    return has_scheme(url) && ((BOOL (*)(id, SEL, id))objc_msgSend)(
        shared_workspace(), sel_registerName("openURL:"), (id)url);
}

libcocoa_ref libcocoa_workspace_default_app_url(libcocoa_ref url)
{
    if (!has_scheme(url)) {
        return NULL;
    }
    return (libcocoa_ref)((id (*)(id, SEL, id))objc_msgSend)(
        shared_workspace(), sel_registerName("URLForApplicationToOpenURL:"), (id)url);
}
