#ifndef LIBCOCOA_BOX_H
#define LIBCOCOA_BOX_H

#include "native.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Main thread. Creates an owned NSBox with a copied UTF-8 title and a
 * detached content view that AppKit retains and resizes. Pass NULL for
 * the default content view, or an empty title to omit the heading. */
libcocoa_ref libcocoa_box_create(const char *title, libcocoa_ref content);
/* Returns the borrowed content view. Add the group's controls to it. */
libcocoa_ref libcocoa_box_content(libcocoa_ref box);

#ifdef __cplusplus
}
#endif

#endif
