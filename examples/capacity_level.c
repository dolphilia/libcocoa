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
    libcocoa_ref earlier;
} Example;

static void apply(void *context)
{
    Example *example = context;
    libcocoa_capacity_indicator_set_fraction(example->level, libcocoa_slider_value(example->slider));
}

static void change_thresholds(void *context)
{
    Example *example = context;
    bool earlier = libcocoa_checkbox_checked(example->earlier);
    libcocoa_capacity_indicator_set_thresholds(example->level, earlier ? 0.55 : 0.70, earlier ? 0.75 : 0.90);
}

static void start(void *context)
{
    Example *example = context;
    example->window = libcocoa_window_create(LIBCOCOA_WINDOW_STANDARD, 420, 130, "Capacity");
    example->slider = libcocoa_slider_create(0, 1, 0.65);
    example->level = libcocoa_capacity_indicator_create(0.70, 0.90);
    libcocoa_ref button = libcocoa_control_button("Apply Usage", apply, example);
    example->earlier = libcocoa_control_checkbox("Earlier Warnings", false, change_thresholds, example);
    if (!example->window || !example->slider || !example->level || !button || !example->earlier) {
        fputs("Could not create the capacity window.\n", stderr);
        exit(EXIT_FAILURE);
    }
    apply(example);
    const libcocoa_ref inputs[] = {example->slider, button, example->earlier};
    libcocoa_ref toolbar = libcocoa_stack_create(false, 8, inputs, 3);
    libcocoa_window_layout(example->window, toolbar, example->level, 12, 8);
    libcocoa_release(toolbar);
    libcocoa_release(button);
    libcocoa_window_minimum(example->window, 400, 100);
    libcocoa_window_center(example->window);
    libcocoa_window_focus(example->window);
}

static void shutdown(void *context)
{
    Example *example = context;
    libcocoa_release(example->window);
    libcocoa_release(example->level);
    libcocoa_release(example->slider);
    libcocoa_release(example->earlier);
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
