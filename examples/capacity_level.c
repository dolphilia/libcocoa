#include <libcocoa/interface.h>
#include <libcocoa/level_indicator.h>
#include <libcocoa/slider.h>
#include <libcocoa/windows.h>

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    libcocoa_ref window;
    libcocoa_ref slider;
    libcocoa_ref level;
} Example;

static void apply(void *context)
{
    Example *example = context;
    libcocoa_capacity_indicator_set_fraction(example->level, libcocoa_slider_value(example->slider));
}

static void start(void *context)
{
    Example *example = context;
    example->window = libcocoa_window_create(LIBCOCOA_WINDOW_STANDARD, 300, 130, "Capacity");
    example->slider = libcocoa_slider_create(0, 1, 0.45);
    example->level = libcocoa_capacity_indicator_create(0.70, 0.90);
    libcocoa_ref button = libcocoa_control_button("Apply Usage", apply, example);
    if (!example->window || !example->slider || !example->level || !button) {
        fputs("Could not create the capacity window.\n", stderr);
        exit(EXIT_FAILURE);
    }
    apply(example);
    const libcocoa_ref inputs[] = {example->slider, button};
    libcocoa_ref toolbar = libcocoa_stack_create(false, 8, inputs, 2);
    libcocoa_window_layout(example->window, toolbar, example->level, 12, 8);
    libcocoa_release(toolbar);
    libcocoa_release(button);
    libcocoa_window_minimum(example->window, 270, 100);
    libcocoa_window_center(example->window);
    libcocoa_window_focus(example->window);
}

static void shutdown(void *context)
{
    Example *example = context;
    libcocoa_release(example->window);
    libcocoa_release(example->level);
    libcocoa_release(example->slider);
}

int main(void)
{
    Example example = {0};
    const libcocoa_application_callbacks callbacks = {
        .quit_title = "Quit Capacity", .quit_after_last_window = true,
        .start = start, .shutdown = shutdown, .context = &example,
    };
    libcocoa_application_run(&callbacks);
    return EXIT_SUCCESS;
}
