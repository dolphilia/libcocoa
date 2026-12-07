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
/* Invalid input returns false and leaves the current value in place. */
bool libcocoa_date_picker_set_date(libcocoa_ref picker, double date);

#ifdef __cplusplus
}
#endif

#endif
