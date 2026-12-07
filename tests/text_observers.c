#include <libcocoa/interface.h>
#include <libcocoa/libcocoa.h>
#include <libcocoa/text_editor.h>

#include <stdio.h>
#include <stdlib.h>

#define CHECK(condition) do { \
    if (!(condition)) { \
        fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #condition); \
        return EXIT_FAILURE; \
    } \
} while (0)

typedef struct {
    libcocoa_ref editor;
    unsigned calls;
    bool removed;
} Observation;

static void handler(void *context)
{
    Observation *observation = context;
    ++observation->calls;
    observation->removed = libcocoa_text_editor_set_selection_callback(observation->editor, NULL, NULL);
}

int main(void)
{
    libcocoa_ref pool = libcocoa_pool_create();
    CHECK(NSApplication_sharedApplication());
    libcocoa_ref first, second;
    libcocoa_ref first_scroll = libcocoa_text_editor_create(&first);
    libcocoa_ref second_scroll = libcocoa_text_editor_create(&second);
    CHECK(first_scroll && second_scroll);
    libcocoa_text_log_write(first, "first", false);
    libcocoa_text_log_write(second, "second", false);
    Observation original = {.editor = first}, replacement = {.editor = first};
    CHECK(!libcocoa_text_editor_set_selection_callback(NULL, handler, &original));
    CHECK(libcocoa_text_editor_set_selection_callback(first, handler, &original));
    CHECK(libcocoa_text_editor_set_selection_callback(first, handler, &replacement));
    CHECK(libcocoa_text_editor_select(second, (libcocoa_text_range){1, 1}));
    CHECK(!original.calls && !replacement.calls);
    CHECK(libcocoa_text_editor_select(first, (libcocoa_text_range){1, 1}));
    CHECK(!original.calls && replacement.calls == 1 && replacement.removed);
    CHECK(libcocoa_text_editor_select(first, (libcocoa_text_range){0, 0}));
    CHECK(replacement.calls == 1);
    libcocoa_release(second_scroll);
    libcocoa_release(first_scroll);
    libcocoa_pool_drain(pool);
    return EXIT_SUCCESS;
}
