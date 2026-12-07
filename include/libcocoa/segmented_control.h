#ifndef LIBCOCOA_SEGMENTED_CONTROL_H
#define LIBCOCOA_SEGMENTED_CONTROL_H

#include "panels.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Main thread, macOS 10.12+. Creates an owned single-selection control
 * with copied UTF-8 labels and the first segment selected. */
libcocoa_ref libcocoa_segmented_control_create(const char *const *labels, size_t count);
/* Returns the zero-based selection, or -1 if no segment is selected. */
long libcocoa_segmented_control_selection(libcocoa_ref control);
/* Invalid indexes leave the selection unchanged. Sends no action. */
bool libcocoa_segmented_control_select(libcocoa_ref control, size_t index);
/* Controls whether the user can choose a segment. Invalid indexes leave
 * all segments unchanged. Changing availability does not send an action. */
bool libcocoa_segmented_control_set_enabled(libcocoa_ref control, size_t index, bool enabled);
/* The callback runs on user action. NULL clears it. Keep context alive
 * while registered and until any current callback returns. */
bool libcocoa_segmented_control_set_callback(libcocoa_ref control, libcocoa_callback callback, void *context);

#ifdef __cplusplus
}
#endif

#endif
