#include "libcocoa/drawing.h"

#include <CoreGraphics/CoreGraphics.h>

static CGRect cg_rect(libcocoa_drawing_rect rect)
{
    return CGRectMake(rect.x, rect.y, rect.width, rect.height);
}

void libcocoa_drawing_begin(libcocoa_drawing_ref drawing, libcocoa_drawing_rect clip,
                            uint32_t argb, double width)
{
    CGContextRef context = (CGContextRef)drawing;
    CGContextSaveGState(context);
    CGContextClipToRect(context, cg_rect(clip));
    CGColorSpaceRef space = CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
    const CGFloat components[] = {((argb >> 16) & 255) / 255.0, ((argb >> 8) & 255) / 255.0,
                                  (argb & 255) / 255.0, (argb >> 24) / 255.0};
    if (space) {
        CGColorRef color = CGColorCreate(space, components);
        if (color) {
            CGContextSetFillColorWithColor(context, color);
            CGContextSetStrokeColorWithColor(context, color);
            CGColorRelease(color);
        }
        CGColorSpaceRelease(space);
    }
    CGContextSetLineWidth(context, width);
}

void libcocoa_drawing_end(libcocoa_drawing_ref drawing)
{
    CGContextRestoreGState((CGContextRef)drawing);
}

void libcocoa_drawing_rectangle(libcocoa_drawing_ref drawing, libcocoa_drawing_rect rect, bool stroke)
{
    if (stroke) {
        CGContextStrokeRect((CGContextRef)drawing, cg_rect(rect));
    } else {
        CGContextFillRect((CGContextRef)drawing, cg_rect(rect));
    }
}

void libcocoa_drawing_ellipse(libcocoa_drawing_ref drawing, libcocoa_drawing_rect rect, bool stroke)
{
    if (stroke) {
        CGContextStrokeEllipseInRect((CGContextRef)drawing, cg_rect(rect));
    } else {
        CGContextFillEllipseInRect((CGContextRef)drawing, cg_rect(rect));
    }
}

void libcocoa_drawing_line(libcocoa_drawing_ref drawing, libcocoa_drawing_rect line)
{
    CGContextRef context = (CGContextRef)drawing;
    CGContextSetLineCap(context, kCGLineCapRound);
    CGContextMoveToPoint(context, line.x, line.y);
    CGContextAddLineToPoint(context, line.x + line.width, line.y + line.height);
    CGContextStrokePath(context);
}

void libcocoa_drawing_start_polyline(libcocoa_drawing_ref drawing, double x, double y)
{
    CGContextRef context = (CGContextRef)drawing;
    CGContextSetLineCap(context, kCGLineCapButt);
    CGContextSetLineJoin(context, kCGLineJoinMiter);
    CGContextSetMiterLimit(context, 4);
    CGContextBeginPath(context);
    CGContextMoveToPoint(context, x, y);
}

void libcocoa_drawing_line_to(libcocoa_drawing_ref drawing, double x, double y)
{
    CGContextAddLineToPoint((CGContextRef)drawing, x, y);
}

void libcocoa_drawing_stroke_path(libcocoa_drawing_ref drawing) { CGContextStrokePath((CGContextRef)drawing); }
