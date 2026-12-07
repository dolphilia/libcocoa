#ifndef LIBCOCOA_PROGRESS_INDICATOR_H
#define LIBCOCOA_PROGRESS_INDICATOR_H

#include "native.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Main thread. Returns an owned determinate progress bar starting at zero. */
libcocoa_ref libcocoa_progress_indicator_create(void);
/* Finite fractions from 0 through 1 are accepted. Invalid values leave
 * the bar unchanged and return false. */
bool libcocoa_progress_indicator_set_fraction(libcocoa_ref indicator, double fraction);
/* Returns NaN for NULL. */
double libcocoa_progress_indicator_fraction(libcocoa_ref indicator);

#ifdef __cplusplus
}
#endif

#endif
