#include <libcocoa/image_view.h>
#include <libcocoa/interface.h>
#include <libcocoa/windows.h>

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    libcocoa_ref window;
    libcocoa_ref image_view;
    libcocoa_ref filled;
} Example;

static bool show_symbol(Example *example)
{
    bool filled = libcocoa_checkbox_checked(example->filled);
    libcocoa_ref image = libcocoa_image_create_system_symbol(filled ? "star.fill" : "star",
        filled ? "Filled star" : "Outline star");
    bool shown = image && libcocoa_image_view_set_image(example->image_view, image);
    libcocoa_release(image);
    return shown;
}

static void set_filled(void *context)
{
    show_symbol(context);
}

static void start(void *context)
{
    Example *example = context;
    example->window = libcocoa_window_create(LIBCOCOA_WINDOW_STANDARD, 345, 180, "System Symbol");
    example->image_view = libcocoa_image_view_create();
    example->filled = libcocoa_control_checkbox("Filled Star", false, set_filled, example);
    if (!example->window || !example->image_view || !example->filled || !show_symbol(example)) {
        fputs("Could not display the symbol. macOS 11 or later is required.\n", stderr);
        exit(EXIT_FAILURE);
    }
    libcocoa_image_view_set_scaling(example->image_view, LIBCOCOA_IMAGE_SCALE_ACTUAL_SIZE);
    const libcocoa_ref controls[] = {example->filled};
    libcocoa_ref header = libcocoa_stack_create(false, 8, controls, sizeof(controls) / sizeof(controls[0]));
    libcocoa_window_layout(example->window, header, example->image_view, 12, 8);
    libcocoa_release(header);
    libcocoa_window_minimum(example->window, 300, 150);
    libcocoa_window_center(example->window);
    libcocoa_window_focus(example->window);
}

static void shutdown(void *context)
{
    Example *example = context;
    libcocoa_release(example->window);
    libcocoa_release(example->image_view);
    libcocoa_release(example->filled);
}

int main(void)
{
    Example example = {0};
    const libcocoa_application_callbacks callbacks = {
        .quit_title = "Quit System Symbol", .quit_after_last_window = true,
        .start = start, .shutdown = shutdown, .context = &example,
    };
    libcocoa_application_run(&callbacks);
    return EXIT_SUCCESS;
}
