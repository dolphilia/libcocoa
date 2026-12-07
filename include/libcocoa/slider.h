#ifndef LIBCOCOA_SLIDER_H
#define LIBCOCOA_SLIDER_H

#include "native.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Main thread, macOS 10.12+. Returns an owned horizontal slider. The
 * bounds must be increasing, their span finite, and value must be in range. */
libcocoa_ref libcocoa_slider_create(double minimum, double maximum, double value);
/* Returns the slider value, or NaN for NULL. */
double libcocoa_slider_value(libcocoa_ref slider);
/* Rejects non-finite and out-of-range values without moving the slider. */
bool libcocoa_slider_set_value(libcocoa_ref slider, double value);

#ifdef __cplusplus
}
#endif

#endif
