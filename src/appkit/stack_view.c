#include "libcocoa/appkit/stack_view.h"
#include "libcocoa/interface.h"

#include <float.h>
#include <math.h>

id NSStackView_create(void) {
    Class stackClass = objc_getClass("NSStackView");
    if (class_getInstanceMethod(stackClass, sel_registerName("addArrangedSubview:")) == NULL) {
        return nil;
    }

    id stack = ((id (*)(Class, SEL))objc_msgSend)(stackClass, sel_registerName("alloc"));
    stack = ((id (*)(id, SEL, CGRect))objc_msgSend)(stack,
        sel_registerName("initWithFrame:"), CGRectZero);
    const NSInteger fillDistribution = 0; // NSStackViewDistributionFill
    ((void (*)(id, SEL, NSInteger))objc_msgSend)(stack,
        sel_registerName("setDistribution:"), fillDistribution);
    return stack;
}

void NSStackView_setOrientation(id stack, NSUserInterfaceLayoutOrientation orientation) {
    ((void (*)(id, SEL, NSUserInterfaceLayoutOrientation))objc_msgSend)(stack,
        sel_registerName("setOrientation:"), orientation);
}

void NSStackView_setSpacing(id stack, CGFloat spacing) {
    ((void (*)(id, SEL, CGFloat))objc_msgSend)(stack, sel_registerName("setSpacing:"), spacing);
}

void NSStackView_addArrangedSubview(id stack, id view) {
    ((void (*)(id, SEL, id))objc_msgSend)(stack, sel_registerName("addArrangedSubview:"), view);
}

static bool is_stack_view(libcocoa_ref stack)
{
    return ((BOOL (*)(id, SEL, Class))objc_msgSend)((id)stack, sel_registerName("isKindOfClass:"),
        objc_getClass("NSStackView"));
}

bool libcocoa_stack_set_spacing_after(libcocoa_ref stack, libcocoa_ref view, double points)
{
    bool use_default = points == LIBCOCOA_STACK_DEFAULT_SPACING;
    SEL set_spacing = sel_registerName("setCustomSpacing:afterView:");
    if (!isfinite(points) || (!use_default && points < 0) || points >= FLT_MAX || !view ||
        !is_stack_view(stack) || !class_getInstanceMethod(object_getClass((id)stack), set_spacing)) {
        return false;
    }
    id arranged = ((id (*)(id, SEL))objc_msgSend)((id)stack, sel_registerName("arrangedSubviews"));
    NSUInteger index = ((NSUInteger (*)(id, SEL, id))objc_msgSend)(
        arranged, sel_registerName("indexOfObjectIdenticalTo:"), (id)view);
    if (index >= libcocoa_array_count((libcocoa_ref)arranged)) {
        return false;
    }
    /* NSStackViewSpacingUseDefault from AppKit. */
    CGFloat spacing = use_default ? FLT_MAX : points;
    ((void (*)(id, SEL, CGFloat, id))objc_msgSend)(
        (id)stack, set_spacing, spacing, (id)view);
    return true;
}

bool libcocoa_stack_set_alignment(libcocoa_ref stack, libcocoa_stack_alignment alignment)
{
    if (alignment < LIBCOCOA_STACK_ALIGN_START || alignment > LIBCOCOA_STACK_ALIGN_END ||
        !is_stack_view(stack)) {
        return false;
    }
    enum {
        Top = 3, Bottom = 4, Leading = 5, Trailing = 6, CenterX = 9, CenterY = 10,
    }; /* NSLayoutAttribute */
    const NSInteger horizontal[] = {Top, CenterY, Bottom};
    const NSInteger vertical[] = {Leading, CenterX, Trailing};
    NSInteger direction = ((NSInteger (*)(id, SEL))objc_msgSend)((id)stack, sel_registerName("orientation"));
    NSInteger attribute = direction == NSUserInterfaceLayoutOrientationVertical
        ? vertical[alignment] : horizontal[alignment];
    ((void (*)(id, SEL, NSInteger))objc_msgSend)((id)stack, sel_registerName("setAlignment:"), attribute);
    return true;
}
