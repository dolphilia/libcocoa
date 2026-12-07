#ifndef LIBCOCOA_DATE_PICKER_H
#define LIBCOCOA_DATE_PICKER_H

#include "native.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Main thread. Creates an owned date-and-time picker in the user's local
 * time zone. Values are CFAbsoluteTime seconds from 2001-01-01 00:00 UTC. */
libcocoa_ref libcocoa_date_picker_create(double date);
/* Reads the current date value, or returns NaN for an invalid picker. */
double libcocoa_date_picker_date(libcocoa_ref picker);
/* Invalid input or a value outside the configured limits returns false
 * and leaves the current value in place. */
bool libcocoa_date_picker_set_date(libcocoa_ref picker, double date);
/* Sets inclusive limits in CFAbsoluteTime and moves the current value to
 * the nearest limit if necessary. Both limits must be finite and ordered.
 * On failure the limits and current value stay unchanged. */
bool libcocoa_date_picker_set_limits(libcocoa_ref picker, double minimum, double maximum);

typedef enum {
    LIBCOCOA_DATE_PICKER_DATE_AND_TIME,
    LIBCOCOA_DATE_PICKER_DATE_ONLY,
    LIBCOCOA_DATE_PICKER_TIME_ONLY
} libcocoa_date_picker_components;
/* Chooses which parts of a date the picker displays and lets the user edit.
 * Changing the display leaves the date value and limits in place. */
bool libcocoa_date_picker_set_components(libcocoa_ref picker, libcocoa_date_picker_components components);

#ifdef __cplusplus
}
#endif

#endif
