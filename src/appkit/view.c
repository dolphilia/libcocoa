#include "libcocoa/appkit/view.h"
#include "libcocoa/common/objc_utils.h"
#include "libcocoa/views.h"

void NSView_addSubview(id view, id subview) {
    ((void (*)(id, SEL, id))objc_msgSend)(view, sel_registerName("addSubview:"), subview);
}

void NSView_setFrame(id view, CGRect frame) {
    ((void (*)(id, SEL, CGRect))objc_msgSend)(view, sel_registerName("setFrame:"), frame);
}

libcocoa_ref libcocoa_view_create(double x, double y, double width, double height)
{
    id view = ((id (*)(Class, SEL))objc_msgSend)(objc_getClass("NSView"), sel_registerName("alloc"));
    return (libcocoa_ref)((id (*)(id, SEL, CGRect))objc_msgSend)(view, sel_registerName("initWithFrame:"),
                                                             CGRectMake(x, y, width, height));
}

void libcocoa_view_attach(libcocoa_ref view, libcocoa_ref parent)
{
    NSView_addSubview((id)parent, (id)view);
}

void libcocoa_view_detach(libcocoa_ref view)
{
    ((void (*)(id, SEL))objc_msgSend)((id)view, sel_registerName("removeFromSuperview"));
}

libcocoa_ref libcocoa_view_parent(libcocoa_ref view)
{
    return (libcocoa_ref)((id (*)(id, SEL))objc_msgSend)((id)view, sel_registerName("superview"));
}
