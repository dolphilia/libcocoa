#ifndef LIBCOCOA_IMAGE_VIEW_H
#define LIBCOCOA_IMAGE_VIEW_H

#include "native.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Main thread, macOS 10.5+. Creates an owned NSImageView that fits the image while
 * preserving its aspect ratio. */
libcocoa_ref libcocoa_image_view_create(void);

/* Main thread. Loads an image from a borrowed file NSURL. Pass NULL to
 * clear the image. On failure, returns false and keeps the current image. */
bool libcocoa_image_view_set_file(libcocoa_ref view, libcocoa_ref file_url);

#ifdef __cplusplus
}
#endif

#endif
