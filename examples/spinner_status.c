#include <libcocoa/interface.h>
#include <libcocoa/progress_indicator.h>
#include <libcocoa/windows.h>

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    libcocoa_ref window;
    libcocoa_ref spinner;
    libcocoa_ref visible;
    libcocoa_ref toggle;
    bool running;
} Example;

static void toggle_spinner(void *context)
{
    Example *example = context;
    bool running = !example->running;
    if (libcocoa_progress_spinner_set_running(example->spinner, running)) {
        example->running = running;
        libcocoa_button_set_title(example->toggle, running ? "Stop" : "Start");
    }
}

static void change_visibility(void *context)
{
    Example *example = context;
    libcocoa_progress_spinner_set_visible_when_stopped(example->spinner, libcocoa_checkbox_checked(example->visible));
}

static void start(void *context)
{
    Example *example = context;
    example->window = libcocoa_window_create(LIBCOCOA_WINDOW_STANDARD, 300, 100, "Progress Spinner");
    example->spinner = libcocoa_progress_spinner_create();
    example->toggle = libcocoa_control_button("Start", toggle_spinner, example);
    example->visible = libcocoa_control_checkbox("Show When Stopped", false, change_visibility, example);
    if (!example->window || !example->spinner || !example->toggle || !example->visible) {
        fputs("Could not create the spinner window.\n", stderr);
        exit(EXIT_FAILURE);
    }
    libcocoa_button_set_key_equivalent(example->toggle, "r", LIBCOCOA_BUTTON_KEY_COMMAND);
    const libcocoa_ref controls[] = {example->toggle, example->spinner, example->visible};
    libcocoa_ref row = libcocoa_stack_create(false, 8, controls, 3);
    libcocoa_window_layout(example->window, row, NULL, 12, 8);
    libcocoa_release(row);
    libcocoa_window_minimum(example->window, 285, 80);
    libcocoa_window_center(example->window);
    libcocoa_window_focus(example->window);
}

static void shutdown(void *context)
{
    Example *example = context;
    libcocoa_progress_spinner_set_running(example->spinner, false);
    libcocoa_release(example->window);
    libcocoa_release(example->spinner);
    libcocoa_release(example->visible);
    libcocoa_release(example->toggle);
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
