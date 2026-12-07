#ifndef LIBCOCOA_STEPPER_H
#define LIBCOCOA_STEPPER_H

#include "panels.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Main thread. Creates an owned NSStepper with finite values and a positive
 * increment. Stepping past either limit pins the value at that limit. */
libcocoa_ref libcocoa_stepper_create(double minimum, double maximum, double value, double increment);
/* Returns NaN for an invalid stepper. */
double libcocoa_stepper_value(libcocoa_ref stepper);
/* Returns false for invalid values. A programmatic change sends no action. */
bool libcocoa_stepper_set_value(libcocoa_ref stepper, double value);
/* Registers a callback for user actions. NULL clears it. Keep context
 * alive while registered and until any current callback returns. */
bool libcocoa_stepper_set_callback(libcocoa_ref stepper, libcocoa_callback callback, void *context);

#ifdef __cplusplus
}
#endif

#endif
