#include "libcocoa/appkit/stack_view.h"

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
