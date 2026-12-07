#include "libcocoa/slider.h"
#include "libcocoa/appkit/view.h"
#include "control_action.h"

#include <limits.h>
#include <math.h>

static double get_value(id slider, const char *selector)
{
    return ((double (*)(id, SEL))objc_msgSend)(slider, sel_registerName(selector));
}

static bool is_slider(libcocoa_ref slider)
{
    return ((BOOL (*)(id, SEL, Class))objc_msgSend)(
        (id)slider, sel_registerName("isKindOfClass:"), objc_getClass("NSSlider"));
}

libcocoa_ref libcocoa_slider_create(double minimum, double maximum, double value)
{
    if (!isfinite(minimum) || !isfinite(maximum) || !isfinite(value) ||
        minimum >= maximum || !isfinite(maximum - minimum) || value < minimum || value > maximum) {
        return NULL;
    }

    Class cls = objc_getClass("NSSlider");
    SEL create = sel_registerName("sliderWithValue:minValue:maxValue:target:action:");
    if (!class_getClassMethod(cls, create)) {
        return NULL;
    }
    id slider = ((id (*)(Class, SEL, double, double, double, id, SEL))objc_msgSend)(
        cls, create, value, minimum, maximum, nil, NULL);
    ((void (*)(id, SEL, BOOL))objc_msgSend)(slider, sel_registerName("setVertical:"), NO);
    NSView_setFrame(slider, CGRectMake(0, 0, 160, 24));
    return libcocoa_retain((libcocoa_ref)slider);
}

double libcocoa_slider_value(libcocoa_ref slider)
{
    return slider ? get_value((id)slider, "doubleValue") : NAN;
}

bool libcocoa_slider_set_value(libcocoa_ref slider, double value)
{
    if (!slider || !isfinite(value) || value < get_value((id)slider, "minValue") ||
        value > get_value((id)slider, "maxValue")) {
        return false;
    }
    ((void (*)(id, SEL, double))objc_msgSend)((id)slider, sel_registerName("setDoubleValue:"), value);
    return true;
}

bool libcocoa_slider_set_ticks(libcocoa_ref slider, size_t count, bool snap)
{
    id native = (id)slider;
    if (count == 1 || count > LONG_MAX || !is_slider(slider)) {
        return false;
    }
    ((void (*)(id, SEL, NSInteger))objc_msgSend)(native, sel_registerName("setNumberOfTickMarks:"), (NSInteger)count);
    ((void (*)(id, SEL, BOOL))objc_msgSend)(native, sel_registerName("setAllowsTickMarkValuesOnly:"), snap && count);
    return true;
}

bool libcocoa_slider_set_callback(libcocoa_ref slider, bool continuous, libcocoa_callback callback, void *context)
{
    if (!is_slider(slider) || !libcocoa_control_bind_action(slider, callback, context)) {
        return false;
    }
    if (callback) {
        ((void (*)(id, SEL, BOOL))objc_msgSend)((id)slider, sel_registerName("setContinuous:"), continuous);
    }
    return true;
}
