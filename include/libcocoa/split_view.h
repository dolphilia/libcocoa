#ifndef LIBCOCOA_SPLIT_VIEW_H
#define LIBCOCOA_SPLIT_VIEW_H

#include "native.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Main thread, macOS 10.11+. Returns an owned split view that retains two
 * distinct, detached NSViews. Side by side uses a vertical divider.
 * Otherwise it stacks the panes vertically. The panes start equal. */
libcocoa_ref libcocoa_split_view_create(libcocoa_ref first, libcocoa_ref second, bool side_by_side);
/* Moves the divider to a fraction of its possible range, from 0 through 1.
 * AppKit applies any pane constraints. Returns false for invalid input or
 * if there is no movable divider. */
bool libcocoa_split_view_set_divider_fraction(libcocoa_ref split_view, double fraction);

/* Main thread. Enables AppKit's automatic saving and restoration of pane
 * sizes under a stable UTF-8 name in the app's preferences. Set it once the
 * panes are laid out. Use a distinct name for each independently saved
 * split view. NULL or an empty string disables autosaving. */
bool libcocoa_split_view_set_autosave_name(libcocoa_ref split_view, const char *name);

#ifdef __cplusplus
}
#endif

#endif
