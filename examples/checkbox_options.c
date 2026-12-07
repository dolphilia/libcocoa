#include <libcocoa/interface.h>
#include <libcocoa/windows.h>

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    libcocoa_ref window;
    libcocoa_ref checkbox;
    libcocoa_ref message;
} Example;

static void update_details(void *context)
{
    Example *example = context;
    libcocoa_control_text(example->message,
        libcocoa_checkbox_checked(example->checkbox) ? "Details enabled" : "Details disabled");
}

static void start(void *context)
{
    Example *example = context;
    example->window = libcocoa_window_create(LIBCOCOA_WINDOW_STANDARD, 340, 100, "Checkbox Options");
    example->checkbox = libcocoa_control_checkbox("Show Details", false, update_details, example);
    example->message = libcocoa_control_label("Details disabled");
    if (!example->window || !example->checkbox || !example->message) {
        fputs("Could not create the checkbox window.\n", stderr);
        exit(EXIT_FAILURE);
    }
    libcocoa_window_layout(example->window, example->checkbox, example->message, 12, 8);
    libcocoa_window_center(example->window);
    libcocoa_window_focus(example->window);
}

static void shutdown(void *context)
{
    Example *example = context;
    libcocoa_checkbox_clear_callback(example->checkbox);
    libcocoa_release(example->window);
    libcocoa_release(example->checkbox);
    libcocoa_release(example->message);
}

int main(void)
{
    Example example = {0};
    const libcocoa_application_callbacks callbacks = {
        .quit_title = "Quit Checkbox Options", .quit_after_last_window = true,
        .start = start, .shutdown = shutdown, .context = &example,
    };
    libcocoa_application_run(&callbacks);
    return EXIT_SUCCESS;
}
