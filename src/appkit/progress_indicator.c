#include "libcocoa/progress_indicator.h"
#include "libcocoa/common/types.h"

#include <math.h>

static void set_value(id indicator, const char *selector, double value)
{
    ((void (*)(id, SEL, double))objc_msgSend)(indicator, sel_registerName(selector), value);
}

libcocoa_ref libcocoa_progress_indicator_create(void)
{
    Class cls = objc_getClass("NSProgressIndicator");
    id indicator = ((id (*)(Class, SEL))objc_msgSend)(cls, sel_registerName("alloc"));
    indicator = ((id (*)(id, SEL, CGRect))objc_msgSend)(indicator, sel_registerName("initWithFrame:"),
        CGRectMake(0, 0, 160, 20));
    const NSUInteger bar_style = 0; /* NSProgressIndicatorStyleBar */
    ((void (*)(id, SEL, NSUInteger))objc_msgSend)(indicator, sel_registerName("setStyle:"), bar_style);
    ((void (*)(id, SEL, BOOL))objc_msgSend)(indicator, sel_registerName("setIndeterminate:"), NO);
    set_value(indicator, "setMinValue:", 0);
    set_value(indicator, "setMaxValue:", 1);
    set_value(indicator, "setDoubleValue:", 0);
    return (libcocoa_ref)indicator;
}

bool libcocoa_progress_indicator_set_fraction(libcocoa_ref indicator, double fraction)
{
    if (!indicator || !isfinite(fraction) || fraction < 0 || fraction > 1) {
        return false;
    }
    set_value((id)indicator, "setDoubleValue:", fraction);
    return true;
}

double libcocoa_progress_indicator_fraction(libcocoa_ref indicator)
{
    return indicator ? ((double (*)(id, SEL))objc_msgSend)((id)indicator, sel_registerName("doubleValue")) : NAN;
}
