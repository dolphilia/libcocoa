#include <libcocoa/interface.h>
#include <libcocoa/text_editor.h>
#include <libcocoa/windows.h>

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    libcocoa_ref window;
    libcocoa_ref scroll;
    libcocoa_ref editor;
    libcocoa_ref wrap;
} Example;

static void set_wrap(void *context)
{
    Example *example = context;
    libcocoa_text_editor_set_line_wrap(example->editor, libcocoa_checkbox_checked(example->wrap));
}

static void start(void *context)
{
    Example *example = context;
    example->window = libcocoa_window_create(LIBCOCOA_WINDOW_STANDARD, 460, 280, "Editor Options");
    example->scroll = libcocoa_text_editor_create(&example->editor);
    example->wrap = libcocoa_control_checkbox("Wrap Lines", true, set_wrap, example);
    if (!example->window || !example->scroll || !example->wrap) {
        fputs("Could not create the editor options window.\n", stderr);
        exit(EXIT_FAILURE);
    }
    libcocoa_window_layout(example->window, example->wrap, example->scroll, 12, 8);
    libcocoa_window_minimum(example->window, 240, 160);
    libcocoa_window_center(example->window);
    libcocoa_window_focus(example->window);
    libcocoa_window_focus_view(example->window, example->editor);
    set_wrap(example);
}

static void shutdown(void *context)
{
    Example *example = context;
    libcocoa_checkbox_clear_callback(example->wrap);
    libcocoa_release(example->window);
    libcocoa_release(example->scroll);
    libcocoa_release(example->wrap);
}

int main(void)
{
    Example example = {0};
    const libcocoa_application_callbacks callbacks = {
        .quit_title = "Quit Editor Options", .quit_after_last_window = true,
        .start = start, .shutdown = shutdown, .context = &example,
    };
    libcocoa_application_run(&callbacks);
    return EXIT_SUCCESS;
}
