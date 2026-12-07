#ifndef LIBCOCOA_POPOVER_H
#define LIBCOCOA_POPOVER_H

#include "native.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Main thread, macOS 10.7+. Returns an owned transient NSPopover.
 * Its controller retains the detached content view. Supply positive,
 * finite dimensions in points. */
libcocoa_ref libcocoa_popover_create(libcocoa_ref content, double width, double height);
typedef enum {
    LIBCOCOA_POPOVER_APPLICATION_DEFINED,
    LIBCOCOA_POPOVER_TRANSIENT,
    LIBCOCOA_POPOVER_SEMITRANSIENT
} libcocoa_popover_behavior;
/* Changes how AppKit dismisses the popover. New popovers are transient.
 * With application-defined behavior, close the popover from the app. */
bool libcocoa_popover_set_behavior(libcocoa_ref popover, libcocoa_popover_behavior behavior);
/* Shows the popover next to a view in a visible window. Returns whether
 * the popover is shown after the request. */
bool libcocoa_popover_show(libcocoa_ref popover, libcocoa_ref anchor);
bool libcocoa_popover_is_shown(libcocoa_ref popover);
void libcocoa_popover_close(libcocoa_ref popover);

#ifdef __cplusplus
}
#endif

#endif
