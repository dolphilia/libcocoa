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
    libcocoa_ref label;
    libcocoa_ref limit;
    libcocoa_ref tick_labels;
} Example;

static void update_progress(void *context)
{
    Example *example = context;
    double value = libcocoa_slider_value(example->slider);
    libcocoa_progress_indicator_set_fraction(example->progress, value / 100);
    char text[40];
    snprintf(text, sizeof(text), "Progress: %.0f%%", value);
    libcocoa_control_text(example->label, text);
}

static void update_ticks(Example *example)
{
    double ticks[5];
    const size_t capacity = sizeof(ticks) / sizeof(ticks[0]);
    size_t count = libcocoa_slider_tick_values(example->slider, ticks, capacity);
    char text[90] = "Ticks:";
    size_t used = sizeof("Ticks:") - 1;
    for (size_t i = 0; i < count && i < capacity; ++i) {
        size_t remaining = sizeof(text) - used;
        int length = snprintf(text + used, remaining, "%s %.0f", i ? "," : "", ticks[i]);
        if (length < 0 || (size_t)length >= remaining) break;
        used += (size_t)length;
    }
    libcocoa_control_text(example->tick_labels, text);
}

static void change_range(void *context)
{
    Example *example = context;
    bool limited = libcocoa_checkbox_checked(example->limit);
    if (libcocoa_slider_set_range(example->slider, 0, limited ? 50 : 100)) {
        libcocoa_slider_set_ticks(example->slider, limited ? 3 : 5, true);
        update_ticks(example);
        update_progress(example);
    }
}

static void start(void *context)
{
    Example *example = context;
    example->window = libcocoa_window_create(LIBCOCOA_WINDOW_STANDARD, 360, 158, "Slider Progress");
    example->slider = libcocoa_slider_create(0, 100, 25);
    example->progress = libcocoa_progress_indicator_create();
    example->label = libcocoa_control_label("");
    example->tick_labels = libcocoa_control_label("");
    example->limit = libcocoa_control_checkbox("Limit to 50%", false, change_range, example);
    if (!example->window || !example->slider || !example->progress || !example->label || !example->limit ||
        !example->tick_labels ||
        !libcocoa_slider_set_ticks(example->slider, 5, true) ||
        !libcocoa_slider_set_callback(example->slider, true, update_progress, example)) {
        fputs("Could not create the slider window.\n", stderr);
        exit(EXIT_FAILURE);
    }
    update_progress(example);
    update_ticks(example);
    const libcocoa_ref controls[] = {example->slider, example->progress};
    libcocoa_ref body = libcocoa_stack_create(true, 8, controls, 2);
    libcocoa_stack_fill_equally(body, 0);
    const libcocoa_ref controls_header[] = {example->label, example->limit};
    libcocoa_ref toolbar = libcocoa_stack_create(false, 8, controls_header, 2);
    const libcocoa_ref header_items[] = {toolbar, example->tick_labels};
    libcocoa_ref header = libcocoa_stack_create(true, 8, header_items, 2);
    libcocoa_window_layout(example->window, header, body, 12, 8);
    libcocoa_release(header);
    libcocoa_release(toolbar);
    libcocoa_release(body);
    libcocoa_window_center(example->window);
    libcocoa_window_focus(example->window);
}

static void shutdown(void *context)
{
    Example *example = context;
    libcocoa_slider_set_callback(example->slider, false, NULL, NULL);
    libcocoa_release(example->window);
    libcocoa_release(example->slider);
    libcocoa_release(example->progress);
    libcocoa_release(example->label);
    libcocoa_release(example->limit);
    libcocoa_release(example->tick_labels);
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
