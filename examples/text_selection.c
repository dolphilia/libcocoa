#include <libcocoa/interface.h>
#include <libcocoa/text_editor.h>
#include <libcocoa/windows.h>

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    libcocoa_ref window;
    libcocoa_ref scroll;
    libcocoa_ref editor;
    libcocoa_ref status;
} Example;

static void inspect(void *context)
{
    Example *example = context;
    libcocoa_text_range range;
    if (libcocoa_text_editor_selection(example->editor, &range)) {
        char text[96];
        snprintf(text, sizeof(text), "Position %zu · Length %zu (UTF-16)", range.location, range.length);
        libcocoa_control_text(example->status, text);
    }
}

static void move_to_start(void *context)
{
    Example *example = context;
    if (libcocoa_text_editor_select(example->editor, (libcocoa_text_range){0, 0})) {
        libcocoa_window_focus_view(example->window, example->editor);
        inspect(example);
    }
}

static void start(void *context)
{
    Example *example = context;
    example->window = libcocoa_window_create(LIBCOCOA_WINDOW_STANDARD, 560, 240, "Text Selection");
    example->scroll = libcocoa_text_editor_create(&example->editor);
    example->status = libcocoa_control_label("");
    libcocoa_ref start_button = libcocoa_control_button("Start of Text", move_to_start, example);
    if (!example->window || !example->scroll || !example->status || !start_button ||
        !libcocoa_text_editor_set_selection_callback(example->editor, inspect, example)) {
        fputs("Could not create the text selection window.\n", stderr);
        exit(EXIT_FAILURE);
    }
    const libcocoa_ref controls[] = {start_button, example->status};
    libcocoa_ref toolbar = libcocoa_stack_create(false, 8, controls, 2);
    libcocoa_window_layout(example->window, toolbar, example->scroll, 12, 8);
    libcocoa_release(toolbar);
    libcocoa_release(start_button);
    libcocoa_window_minimum(example->window, 370, 140);
    libcocoa_window_center(example->window);
    libcocoa_window_focus(example->window);
    libcocoa_window_focus_view(example->window, example->editor);
    inspect(example);
}

static void shutdown(void *context)
{
    Example *example = context;
    libcocoa_text_editor_set_selection_callback(example->editor, NULL, NULL);
    libcocoa_release(example->window);
    libcocoa_release(example->scroll);
    libcocoa_release(example->status);
}

int main(void)
{
    Example example = {0};
    const libcocoa_application_callbacks callbacks = {
        .quit_title = "Quit Text Selection", .quit_after_last_window = true,
        .start = start, .shutdown = shutdown, .context = &example,
    };
    libcocoa_application_run(&callbacks);
    return EXIT_SUCCESS;
}
