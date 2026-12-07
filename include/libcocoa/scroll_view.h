#ifndef LIBCOCOA_SCROLL_VIEW_H
#define LIBCOCOA_SCROLL_VIEW_H

#include "native.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Main thread. Returns an owned NSScrollView that retains the detached
 * document view. Size the document larger than the visible area for scrolling.
 * The flags control whether the corresponding scrollbars are provided. */
libcocoa_ref libcocoa_scroll_view_create(libcocoa_ref document, bool horizontal, bool vertical);
/* Reveals a rectangle in the document's local coordinates. Returns true
 * if AppKit scrolled. Invalid or already visible rectangles return false. */
bool libcocoa_scroll_view_reveal(libcocoa_ref scroll, double x, double y, double width, double height);

#ifdef __cplusplus
}
#endif

#endif
