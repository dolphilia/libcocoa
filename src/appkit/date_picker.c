#include "libcocoa/date_picker.h"
#include "libcocoa/common/types.h"

#include <math.h>

enum { TextFieldAndStepper = 0, YearMonthDay = 0x00e0, HourMinuteSecond = 0x000e };

static bool is_date_picker(libcocoa_ref picker)
{
    return ((BOOL (*)(id, SEL, Class))objc_msgSend)(
        (id)picker, sel_registerName("isKindOfClass:"), objc_getClass("NSDatePicker"));
}

libcocoa_ref libcocoa_date_picker_create(double date)
{
    if (!isfinite(date)) {
        return NULL;
    }
    id picker = ((id (*)(Class, SEL))objc_msgSend)(objc_getClass("NSDatePicker"), sel_registerName("alloc"));
    picker = ((id (*)(id, SEL, CGRect))objc_msgSend)(picker, sel_registerName("initWithFrame:"),
        CGRectMake(0, 0, 240, 24));
    ((void (*)(id, SEL, NSUInteger))objc_msgSend)(
        picker, sel_registerName("setDatePickerStyle:"), TextFieldAndStepper);
    ((void (*)(id, SEL, NSUInteger))objc_msgSend)(
        picker, sel_registerName("setDatePickerElements:"), YearMonthDay | HourMinuteSecond);
    if (!libcocoa_date_picker_set_date((libcocoa_ref)picker, date)) {
        libcocoa_release((libcocoa_ref)picker);
        return NULL;
    }
    ((void (*)(id, SEL))objc_msgSend)(picker, sel_registerName("sizeToFit"));
    return (libcocoa_ref)picker;
}

double libcocoa_date_picker_date(libcocoa_ref picker)
{
    if (!is_date_picker(picker)) {
        return NAN;
    }
    CFDateRef date = (CFDateRef)((id (*)(id, SEL))objc_msgSend)((id)picker, sel_registerName("dateValue"));
    return date ? CFDateGetAbsoluteTime(date) : NAN;
}

bool libcocoa_date_picker_set_date(libcocoa_ref picker, double date)
{
    if (!isfinite(date) || !is_date_picker(picker)) {
        return false;
    }
    CFDateRef value = CFDateCreate(kCFAllocatorDefault, date);
    if (!value) {
        return false;
    }
    ((void (*)(id, SEL, id))objc_msgSend)((id)picker, sel_registerName("setDateValue:"), (id)value);
    CFRelease(value);
    return true;
}
