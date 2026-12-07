#include <libcocoa/interface.h>
#include <libcocoa/stepper.h>
#include <libcocoa/windows.h>

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    libcocoa_ref window;
    libcocoa_ref stepper;
    libcocoa_ref label;
    libcocoa_ref wraps;
} Example;

static void update_quantity(void *context)
{
    Example *example = context;
    char text[48];
    snprintf(text, sizeof(text), "Quantity: %.0f", libcocoa_stepper_value(example->stepper));
    libcocoa_control_text(example->label, text);
}

static void change_wraps(void *context)
{
    Example *example = context;
    libcocoa_stepper_set_wraps(example->stepper, libcocoa_checkbox_checked(example->wraps));
}

static void start(void *context)
{
    Example *example = context;
    example->window = libcocoa_window_create(LIBCOCOA_WINDOW_STANDARD, 240, 100, "Quantity");
    example->stepper = libcocoa_stepper_create(1, 5, 2, 1);
    example->label = libcocoa_control_label("");
    example->wraps = libcocoa_control_checkbox("Wrap at Limits", false, change_wraps, example);
    if (!example->window || !example->label || !example->wraps ||
        !libcocoa_stepper_set_callback(example->stepper, update_quantity, example)) {
        fputs("Could not create the quantity controls.\n", stderr);
        exit(EXIT_FAILURE);
    }
    update_quantity(example);
    const libcocoa_ref items[] = {example->label, example->stepper, example->wraps};
    libcocoa_ref row = libcocoa_stack_create(false, 10, items, 3);
    libcocoa_window_layout(example->window, row, NULL, 12, 8);
    libcocoa_release(row);
    libcocoa_window_minimum(example->window, 230, 80);
    libcocoa_window_center(example->window);
    libcocoa_window_focus(example->window);
}

static void shutdown(void *context)
{
    Example *example = context;
    libcocoa_stepper_set_callback(example->stepper, NULL, NULL);
    libcocoa_release(example->window);
    libcocoa_release(example->stepper);
    libcocoa_release(example->label);
    libcocoa_release(example->wraps);
}

int main(void)
{
    Example example = {0};
    const libcocoa_application_callbacks callbacks = {
        .quit_title = "Quit Quantity", .quit_after_last_window = true,
        .start = start, .shutdown = shutdown, .context = &example,
    };
    libcocoa_application_run(&callbacks);
    return EXIT_SUCCESS;
}
