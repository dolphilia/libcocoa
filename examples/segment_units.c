#include <libcocoa/interface.h>
#include <libcocoa/segmented_control.h>
#include <libcocoa/windows.h>

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    libcocoa_ref window;
    libcocoa_ref units;
    libcocoa_ref label;
    libcocoa_ref metric_only;
} Example;

static void update(void *context)
{
    Example *example = context;
    long selected = libcocoa_segmented_control_selection(example->units);
    libcocoa_control_text(example->label, selected == 1 ? "10.0 in" : "25.4 cm");
}

static void change_available_units(void *context)
{
    Example *example = context;
    bool metric_only = libcocoa_checkbox_checked(example->metric_only);
    if (metric_only) {
        libcocoa_segmented_control_select(example->units, 0);
        update(example);
    }
    libcocoa_segmented_control_set_enabled(example->units, 1, !metric_only);
}

static void start(void *context)
{
    Example *example = context;
    const char *labels[] = {"cm", "in"};
    example->window = libcocoa_window_create(LIBCOCOA_WINDOW_STANDARD, 240, 100, "Length");
    example->units = libcocoa_segmented_control_create(labels, 2);
    example->label = libcocoa_control_label("");
    example->metric_only = libcocoa_control_checkbox("Metric Only", false, change_available_units, example);
    if (!example->window || !example->label || !example->metric_only ||
        !libcocoa_segmented_control_set_callback(example->units, update, example)) {
        fputs("Could not create the length controls.\n", stderr);
        exit(EXIT_FAILURE);
    }
    update(example);
    libcocoa_segmented_control_set_tooltip(example->units, 0, "Centimeters");
    libcocoa_segmented_control_set_tooltip(example->units, 1, "Inches");
    const libcocoa_ref items[] = {example->units, example->label, example->metric_only};
    libcocoa_ref row = libcocoa_stack_create(false, 12, items, 3);
    libcocoa_window_layout(example->window, row, NULL, 12, 8);
    libcocoa_release(row);
    libcocoa_window_minimum(example->window, 235, 80);
    libcocoa_window_center(example->window);
    libcocoa_window_focus(example->window);
}

static void shutdown(void *context)
{
    Example *example = context;
    libcocoa_segmented_control_set_callback(example->units, NULL, NULL);
    libcocoa_release(example->window);
    libcocoa_release(example->units);
    libcocoa_release(example->label);
    libcocoa_release(example->metric_only);
}

int main(void)
{
    Example example = {0};
    const libcocoa_application_callbacks callbacks = {
        .quit_title = "Quit Length", .quit_after_last_window = true,
        .start = start, .shutdown = shutdown, .context = &example,
    };
    libcocoa_application_run(&callbacks);
    return EXIT_SUCCESS;
}
