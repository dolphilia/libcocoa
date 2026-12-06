#ifndef LIBCOCOA_VIEWS_H
#define LIBCOCOA_VIEWS_H

#include "native.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Main-thread functions. The caller owns the new view. Its parent also
 * retains it until it is detached. The parent reference is borrowed. */
libcocoa_ref libcocoa_view_create(double x, double y, double width, double height);
void libcocoa_view_attach(libcocoa_ref view, libcocoa_ref parent);
/* Places a child above existing siblings and tracks the parent's size. */
void libcocoa_view_attach_fill(libcocoa_ref view, libcocoa_ref parent);
void libcocoa_view_detach(libcocoa_ref view);
libcocoa_ref libcocoa_view_parent(libcocoa_ref view);

#ifdef __cplusplus
}
#endif

#endif
