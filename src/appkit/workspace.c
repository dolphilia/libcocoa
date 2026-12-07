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

bool libcocoa_workspace_reveal_file_urls(libcocoa_ref urls)
{
    SEL is_kind_of = sel_registerName("isKindOfClass:");
    BOOL (*is_instance)(id, SEL, Class) = (BOOL (*)(id, SEL, Class))objc_msgSend;
    if (!is_instance((id)urls, is_kind_of, objc_getClass("NSArray"))) {
        return false;
    }
    size_t count = libcocoa_array_count(urls);
    if (!count) {
        return false;
    }
    Class url_class = objc_getClass("NSURL");
    for (size_t index = 0; index < count; ++index) {
        libcocoa_ref url = libcocoa_array_at(urls, index);
        if (!is_instance((id)url, is_kind_of, url_class) || !libcocoa_url_is_file(url)) {
            return false;
        }
    }
    id workspace = shared_workspace();
    if (!workspace) {
        return false;
    }
    ((void (*)(id, SEL, id))objc_msgSend)(
        workspace, sel_registerName("activateFileViewerSelectingURLs:"), (id)urls);
    return true;
}
