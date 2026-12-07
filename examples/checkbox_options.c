#include <libcocoa/box.h>
#include <libcocoa/interface.h>
#include <libcocoa/views.h>
#include <libcocoa/windows.h>

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    libcocoa_ref window;
    libcocoa_ref checkbox;
    libcocoa_ref message;
    libcocoa_ref dim;
} Example;

static void update_details(void *context)
{
    Example *example = context;
    libcocoa_view_set_hidden(example->message, !libcocoa_checkbox_checked(example->checkbox));
}

static void update_opacity(void *context)
{
    Example *example = context;
    libcocoa_view_set_opacity(example->message, libcocoa_checkbox_checked(example->dim) ? 0.5 : 1);
}

static void start(void *context)
{
    Example *example = context;
    example->window = libcocoa_window_create(LIBCOCOA_WINDOW_STANDARD, 340, 140, "Checkbox Options");
    example->checkbox = libcocoa_control_checkbox("Show Details", false, update_details, example);
    example->message = libcocoa_control_label("Page layout: Portrait");
    example->dim = libcocoa_control_checkbox("Dim Details", false, update_opacity, example);
    if (!example->window || !example->checkbox || !example->message || !example->dim) {
        fputs("Could not create the checkbox window.\n", stderr);
        exit(EXIT_FAILURE);
    }
    const libcocoa_ref controls[] = {example->checkbox, example->dim, example->message};
    update_details(example);
    libcocoa_ref stack = libcocoa_stack_create(true, 8, controls, 3);
    libcocoa_ref box = libcocoa_box_create("Preview Options", NULL);
    if (!libcocoa_view_attach_inset(stack, libcocoa_box_content(box), 8, 8, 8, 8) ||
        !libcocoa_view_attach_inset(box, libcocoa_window_content(example->window), 12, 12, 12, 12)) {
        fputs("Could not place the options group.\n", stderr);
        exit(EXIT_FAILURE);
    }
    libcocoa_release(stack);
    libcocoa_release(box);
    libcocoa_window_minimum(example->window, 220, 130);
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
    libcocoa_release(example->dim);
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
