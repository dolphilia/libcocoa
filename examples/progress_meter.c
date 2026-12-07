#include <libcocoa/interface.h>
#include <libcocoa/progress_indicator.h>
#include <libcocoa/windows.h>

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    libcocoa_ref window;
    libcocoa_ref progress;
} Example;

static void show_progress(Example *example, double fraction)
{
    if (libcocoa_progress_indicator_set_fraction(example->progress, fraction)) {
        printf("Progress: %.0f%%\n", 100 * fraction);
        fflush(stdout);
    }
}

static void advance(void *context)
{
    Example *example = context;
    double current = libcocoa_progress_indicator_fraction(example->progress);
    show_progress(example, fmin(current + 0.25, 1));
}

static void reset(void *context)
{
    show_progress(context, 0);
}

static void start(void *context)
{
    Example *example = context;
    example->window = libcocoa_window_create(LIBCOCOA_WINDOW_STANDARD, 360, 96, "Progress Meter");
    example->progress = libcocoa_progress_indicator_create();
    if (!example->window || !example->progress) {
        fputs("Could not create the progress window.\n", stderr);
        exit(EXIT_FAILURE);
    }
    const libcocoa_ref buttons[] = {
        libcocoa_control_button("Advance", advance, example),
        libcocoa_control_button("Reset", reset, example),
    };
    libcocoa_ref row = libcocoa_stack_create(false, 8, buttons, 2);
    libcocoa_window_layout(example->window, row, example->progress, 12, 8);
    libcocoa_release(row);
    libcocoa_release(buttons[0]);
    libcocoa_release(buttons[1]);
    libcocoa_window_center(example->window);
    libcocoa_window_focus(example->window);
}

static void shutdown(void *context)
{
    Example *example = context;
    libcocoa_release(example->window);
    libcocoa_release(example->progress);
}

int main(void)
{
    Example example = {0};
    const libcocoa_application_callbacks callbacks = {
        .quit_title = "Quit Progress Meter", .quit_after_last_window = true,
        .start = start, .shutdown = shutdown, .context = &example,
    };
    libcocoa_application_run(&callbacks);
    return EXIT_SUCCESS;
}
