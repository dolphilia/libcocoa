#include <libcocoa/interface.h>
#include <libcocoa/progress_indicator.h>
#include <libcocoa/windows.h>

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    libcocoa_ref window;
    libcocoa_ref spinner;
} Example;

static void show_spinner(void *context)
{
    Example *example = context;
    libcocoa_progress_spinner_set_running(example->spinner, true);
}

static void hide_spinner(void *context)
{
    Example *example = context;
    libcocoa_progress_spinner_set_running(example->spinner, false);
}

static void start(void *context)
{
    Example *example = context;
    example->window = libcocoa_window_create(LIBCOCOA_WINDOW_STANDARD, 300, 100, "Progress Spinner");
    example->spinner = libcocoa_progress_spinner_create();
    libcocoa_ref begin = libcocoa_control_button("Start", show_spinner, example);
    libcocoa_ref stop = libcocoa_control_button("Stop", hide_spinner, example);
    if (!example->window || !example->spinner || !begin || !stop) {
        fputs("Could not create the spinner window.\n", stderr);
        exit(EXIT_FAILURE);
    }
    const libcocoa_ref controls[] = {begin, stop, example->spinner};
    libcocoa_ref row = libcocoa_stack_create(false, 8, controls, 3);
    libcocoa_window_layout(example->window, row, NULL, 12, 8);
    libcocoa_release(begin);
    libcocoa_release(stop);
    libcocoa_release(row);
    libcocoa_window_minimum(example->window, 220, 80);
    libcocoa_window_center(example->window);
    libcocoa_window_focus(example->window);
}

static void shutdown(void *context)
{
    Example *example = context;
    hide_spinner(example);
    libcocoa_release(example->window);
    libcocoa_release(example->spinner);
}

int main(void)
{
    Example example = {0};
    const libcocoa_application_callbacks callbacks = {
        .quit_title = "Quit Progress Spinner", .quit_after_last_window = true,
        .start = start, .shutdown = shutdown, .context = &example,
    };
    libcocoa_application_run(&callbacks);
    return EXIT_SUCCESS;
}
