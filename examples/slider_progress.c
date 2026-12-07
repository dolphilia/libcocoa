#include <libcocoa/interface.h>
#include <libcocoa/progress_indicator.h>
#include <libcocoa/slider.h>
#include <libcocoa/windows.h>

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    libcocoa_ref window;
    libcocoa_ref slider;
    libcocoa_ref progress;
} Example;

static void apply(void *context)
{
    Example *example = context;
    libcocoa_progress_indicator_set_fraction(example->progress, libcocoa_slider_value(example->slider) / 100);
}

static void start(void *context)
{
    Example *example = context;
    example->window = libcocoa_window_create(LIBCOCOA_WINDOW_STANDARD, 360, 130, "Slider Progress");
    example->slider = libcocoa_slider_create(0, 100, 25);
    example->progress = libcocoa_progress_indicator_create();
    if (!example->window || !example->slider || !example->progress ||
        !libcocoa_slider_set_ticks(example->slider, 5, true)) {
        fputs("Could not create the slider window.\n", stderr);
        exit(EXIT_FAILURE);
    }
    apply(example);
    libcocoa_ref button = libcocoa_control_button("Apply", apply, example);
    const libcocoa_ref controls[] = {example->slider, example->progress};
    libcocoa_ref body = libcocoa_stack_create(true, 8, controls, 2);
    libcocoa_stack_fill_equally(body, 0);
    libcocoa_window_layout(example->window, button, body, 12, 8);
    libcocoa_release(body);
    libcocoa_release(button);
    libcocoa_window_center(example->window);
    libcocoa_window_focus(example->window);
}

static void shutdown(void *context)
{
    Example *example = context;
    libcocoa_release(example->window);
    libcocoa_release(example->slider);
    libcocoa_release(example->progress);
}

int main(void)
{
    Example example = {0};
    const libcocoa_application_callbacks callbacks = {
        .quit_title = "Quit Slider Progress", .quit_after_last_window = true,
        .start = start, .shutdown = shutdown, .context = &example,
    };
    libcocoa_application_run(&callbacks);
    return EXIT_SUCCESS;
}
