#ifndef LIBCOCOA_TABLE_VIEW_H
#define LIBCOCOA_TABLE_VIEW_H

#include "native.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Main thread, macOS 10.12+. Returns an owned scrollable single-column
 * view. It copies the UTF-8 rows; NULL rows is valid when count is zero.
 * Returns NULL for invalid input or if the view cannot be created. */
libcocoa_ref libcocoa_table_create(const char *const *rows, size_t count);

/* Copies the replacement rows and clears selection. NULL with count zero
 * empties the table. On failure the data and selection stay unchanged. */
bool libcocoa_table_replace_rows(libcocoa_ref table, const char *const *rows, size_t count);

/* Zero-based row index, or -1 when there is no selection. */
ptrdiff_t libcocoa_table_selected_row(libcocoa_ref table);
/* Pass -1 to clear selection. An out-of-range row returns false and
 * leaves the selection unchanged. */
bool libcocoa_table_select_row(libcocoa_ref table, ptrdiff_t row);
/* Scrolls the zero-based row into view while preserving the selection.
 * Returns false for an invalid table or row. */
bool libcocoa_table_reveal_row(libcocoa_ref table, ptrdiff_t row);

typedef void (*libcocoa_table_selection_callback)(void *context, ptrdiff_t row);
/* Sets one main-thread callback for selection changes. The row is -1 when
 * cleared. Keep context alive while registered. A NULL callback removes
 * the registration, including from inside the callback. */
bool libcocoa_table_set_selection_callback(libcocoa_ref table,
                                          libcocoa_table_selection_callback callback, void *context);

#ifdef __cplusplus
}
#endif

#endif
