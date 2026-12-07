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
/* Sets the number of tick marks, including both endpoints. Use zero to
 * remove the marks and disable snapping, or at least two to show marks.
 * When snap is true, AppKit restricts the slider to the marked values.
 * Invalid input leaves the slider unchanged. */
bool libcocoa_slider_set_ticks(libcocoa_ref slider, size_t count, bool snap);

#ifdef __cplusplus
}
#endif

#endif
