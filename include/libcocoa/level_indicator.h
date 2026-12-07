#ifndef LIBCOCOA_LEVEL_INDICATOR_H
#define LIBCOCOA_LEVEL_INDICATOR_H

#include "native.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Main thread, macOS 10.10+. Creates an owned read-only capacity indicator.
 * Set warning and critical thresholds in increasing order from 0 through 1. */
libcocoa_ref libcocoa_capacity_indicator_create(double warning, double critical);
/* Accepts finite fractions from 0 through 1. Returns false on invalid input. */
bool libcocoa_capacity_indicator_set_fraction(libcocoa_ref indicator, double fraction);

#ifdef __cplusplus
}
#endif

#endif
