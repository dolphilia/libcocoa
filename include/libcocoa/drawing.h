#ifndef LIBCOCOA_DRAWING_H
#define LIBCOCOA_DRAWING_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct libcocoa_drawing *libcocoa_drawing_ref;
typedef struct { double x, y, width, height; } libcocoa_drawing_rect;

/* Current context is borrowed during an AppKit draw callback. */
libcocoa_drawing_ref libcocoa_drawing_current(void);
void libcocoa_drawing_begin(libcocoa_drawing_ref drawing, libcocoa_drawing_rect clip,
                            uint32_t argb, double width);
void libcocoa_drawing_end(libcocoa_drawing_ref drawing);
void libcocoa_drawing_rectangle(libcocoa_drawing_ref drawing, libcocoa_drawing_rect rect, bool stroke);
void libcocoa_drawing_ellipse(libcocoa_drawing_ref drawing, libcocoa_drawing_rect rect, bool stroke);
void libcocoa_drawing_line(libcocoa_drawing_ref drawing, libcocoa_drawing_rect line);
void libcocoa_drawing_start_polyline(libcocoa_drawing_ref drawing, double x, double y);
void libcocoa_drawing_line_to(libcocoa_drawing_ref drawing, double x, double y);
void libcocoa_drawing_stroke_path(libcocoa_drawing_ref drawing);
void libcocoa_drawing_text(libcocoa_drawing_rect rect, const char *text, const char *font_family,
                           double size, uint32_t argb, bool centered);

#ifdef __cplusplus
}
#endif

#endif
