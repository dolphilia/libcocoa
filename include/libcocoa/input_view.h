#ifndef LIBCOCOA_INPUT_VIEW_H
#define LIBCOCOA_INPUT_VIEW_H

#include "text_input.h"

#ifdef __cplusplus
extern "C" {
#endif

/* A transparent first-responder view for hosts that draw their own content,
 * such as editors. Draw underneath it with raster_view or another sibling.
 * All coordinates are logical points with a top-left origin. */

enum {
    LIBCOCOA_MODIFIER_SHIFT = 1u << 0,
    LIBCOCOA_MODIFIER_CONTROL = 1u << 1,
    LIBCOCOA_MODIFIER_OPTION = 1u << 2,
    LIBCOCOA_MODIFIER_COMMAND = 1u << 3
};

typedef struct {
    uint16_t key_code;        /* Hardware virtual key code. */
    unsigned modifiers;
    const char *characters;   /* UTF-8, ignoring modifiers. Borrowed during the callback. */
    bool repeat;
} libcocoa_input_key;

typedef enum {
    LIBCOCOA_INPUT_POINTER_DOWN, LIBCOCOA_INPUT_POINTER_DRAG, LIBCOCOA_INPUT_POINTER_UP
} libcocoa_input_pointer_kind;

typedef struct {
    libcocoa_input_pointer_kind kind;
    double x, y;
    unsigned modifiers;
    int click_count;
} libcocoa_input_pointer;

typedef struct {
    double x, y;
    double delta_x, delta_y;  /* Positive values move toward the document start. */
    bool precise;             /* Points when true, otherwise wheel lines. */
    unsigned modifiers;
} libcocoa_input_scroll;

/* Every callback is optional. */
typedef struct {
    /* Offered key equivalents, and key presses that the text input client left
     * unhandled. Return true to consume. */
    bool (*key)(void *context, const libcocoa_input_key *key);
    /* An AppKit key binding action such as "moveUp:" or "deleteForward:".
     * The name is borrowed. Return true when handled. */
    bool (*command)(void *context, const char *selector);
    void (*pointer)(void *context, const libcocoa_input_pointer *pointer);
    void (*scroll)(void *context, const libcocoa_input_scroll *scroll);
    /* True only while this view is first responder of the key window. */
    void (*focus)(void *context, bool focused);
} libcocoa_input_view_callbacks;

/* Main-thread functions. The caller owns the view. Invalidate it before
 * freeing the callback context. */
libcocoa_ref libcocoa_input_view_create(const libcocoa_input_view_callbacks *callbacks, void *context);
/* Fills the parent above its other subviews. */
bool libcocoa_input_view_attach(libcocoa_ref view, libcocoa_ref parent);
/* A client from libcocoa_text_input_create or a bridge built on it. It sees
 * key and mouse events first. Held weakly. NULL removes it. */
void libcocoa_input_view_set_text_input(libcocoa_ref view, libcocoa_ref input);
bool libcocoa_input_view_take_focus(libcocoa_ref view);
/* Stops callbacks and removes the view from its parent. */
void libcocoa_input_view_invalidate(libcocoa_ref view);

#ifdef __cplusplus
}
#endif
#endif
