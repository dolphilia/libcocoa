#include "libcocoa/scroll_view.h"
#include "libcocoa/common/types.h"
#include "libcocoa/views.h"

#include <math.h>

static bool is_kind_of(libcocoa_ref view, const char *class_name)
{
    return ((BOOL (*)(id, SEL, Class))objc_msgSend)(
        (id)view, sel_registerName("isKindOfClass:"), objc_getClass(class_name));
}

libcocoa_ref libcocoa_scroll_view_create(libcocoa_ref document, bool horizontal, bool vertical)
{
    if (!is_kind_of(document, "NSView") || libcocoa_view_parent(document)) {
        return NULL;
    }
    id scroll = ((id (*)(Class, SEL))objc_msgSend)(objc_getClass("NSScrollView"), sel_registerName("alloc"));
    scroll = ((id (*)(id, SEL, CGRect))objc_msgSend)(scroll, sel_registerName("initWithFrame:"),
        CGRectMake(0, 0, 320, 200));
    ((void (*)(id, SEL, BOOL))objc_msgSend)(scroll, sel_registerName("setHasHorizontalScroller:"), horizontal);
    ((void (*)(id, SEL, BOOL))objc_msgSend)(scroll, sel_registerName("setHasVerticalScroller:"), vertical);
    ((void (*)(id, SEL, id))objc_msgSend)(scroll, sel_registerName("setDocumentView:"), (id)document);
    return (libcocoa_ref)scroll;
}

bool libcocoa_scroll_view_reveal(libcocoa_ref scroll, double x, double y, double width, double height)
{
    if (!isfinite(x) || !isfinite(y) || !isfinite(width) || !isfinite(height) ||
        width <= 0 || height <= 0 || !isfinite(x + width) || !isfinite(y + height) ||
        !is_kind_of(scroll, "NSScrollView")) {
        return false;
    }
    id document = ((id (*)(id, SEL))objc_msgSend)((id)scroll, sel_registerName("documentView"));
    return ((BOOL (*)(id, SEL, CGRect))objc_msgSend)(document,
        sel_registerName("scrollRectToVisible:"), CGRectMake(x, y, width, height));
}
