#ifndef LIBCOCOA_TAB_VIEW_H
#define LIBCOCOA_TAB_VIEW_H

#include "native.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    const char *title;
    libcocoa_ref view;
} libcocoa_tab;

/* Main thread. Returns an owned NSTabView with copied UTF-8 titles and
 * retained, distinct, detached child views. The first tab starts selected.
 * A zero count creates an empty tab view. Invalid input leaves views detached. */
libcocoa_ref libcocoa_tab_view_create(const libcocoa_tab *tabs, size_t count);
/* The zero-based selection, or -1 when no tab is selected. */
ptrdiff_t libcocoa_tab_view_selected_index(libcocoa_ref tabs);
/* An out-of-range index returns false and leaves selection unchanged. */
bool libcocoa_tab_view_select(libcocoa_ref tabs, size_t index);

#ifdef __cplusplus
}
#endif

#endif
