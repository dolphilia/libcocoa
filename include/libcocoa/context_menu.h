#ifndef LIBCOCOA_CONTEXT_MENU_H
#define LIBCOCOA_CONTEXT_MENU_H

#include "panels.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    const char *title;
    libcocoa_callback invoke;
    void *context;
} libcocoa_context_menu_item;

/* Main thread. Creates an owned NSMenu from a nonempty array. Titles are
 * copied. Keep each context valid while the menu can invoke its action. */
libcocoa_ref libcocoa_context_menu_create(const libcocoa_context_menu_item *items, size_t count);
/* Main thread. The view retains the menu. Pass NULL to remove it. */
bool libcocoa_view_set_context_menu(libcocoa_ref view, libcocoa_ref menu);

#ifdef __cplusplus
}
#endif

#endif
