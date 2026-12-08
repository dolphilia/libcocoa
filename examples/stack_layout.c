#include <libcocoa/interface.h>
#include <libcocoa/windows.h>

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    libcocoa_ref window;
    libcocoa_ref stack;
    libcocoa_ref heading;
    libcocoa_ref gap;
    libcocoa_ref center;
    libcocoa_ref heading_last;
    libcocoa_ref insert_pickup;
    bool pickup_visible;
} Example;

static void change_gap(void *context)
{
    Example *example = context;
    double points = libcocoa_checkbox_checked(example->gap) ? 26 : LIBCOCOA_STACK_DEFAULT_SPACING;
    libcocoa_stack_set_spacing_after(example->stack, example->heading, points);
}

static void change_alignment(void *context)
{
    Example *example = context;
    libcocoa_stack_set_alignment(example->stack, libcocoa_checkbox_checked(example->center)
        ? LIBCOCOA_STACK_ALIGN_CENTER : LIBCOCOA_STACK_ALIGN_START);
}

static void move_heading(void *context)
{
    Example *example = context;
    size_t last = example->pickup_visible ? 3 : 2;
    size_t index = libcocoa_checkbox_checked(example->heading_last) ? last : 0;
    libcocoa_stack_move_view(example->stack, example->heading, index);
}

static void add_pickup(void *context)
{
    Example *example = context;
    if (example->pickup_visible) {
        return;
    }
    libcocoa_ref row = libcocoa_control_label("Pickup window: 2–4 PM");
    if (libcocoa_stack_insert_view(example->stack, row, 1)) {
        example->pickup_visible = true;
        libcocoa_control_set_enabled(example->insert_pickup, false);
    }
    libcocoa_release(row);
}

static void start(void *context)
{
    Example *example = context;
    example->window = libcocoa_window_create(LIBCOCOA_WINDOW_STANDARD, 385, 225, "Stack Layout");
    example->heading = libcocoa_control_label("Shipment Details");
    libcocoa_ref detail = libcocoa_control_label("Packing items for the afternoon pickup.");
    libcocoa_ref footer = libcocoa_control_label("Tracking updates appear here.");
    example->gap = libcocoa_control_checkbox("Space After Heading", false, change_gap, example);
    example->center = libcocoa_control_checkbox("Center Rows", false, change_alignment, example);
    example->heading_last = libcocoa_control_checkbox("Heading Last", false, move_heading, example);
    example->insert_pickup = libcocoa_control_button("Add Pickup Window", add_pickup, example);
    if (!example->window || !example->heading || !detail || !footer || !example->gap || !example->center ||
        !example->heading_last || !example->insert_pickup) {
        fputs("Could not create the stack layout window.\n", stderr);
        exit(EXIT_FAILURE);
    }

    const libcocoa_ref content[] = {example->heading, detail, footer};
    example->stack = libcocoa_stack_create(true, 8, content, 3);
    const libcocoa_ref choices[] = {example->gap, example->center, example->heading_last};
    libcocoa_ref options = libcocoa_stack_create(false, 8, choices, 3);
    const libcocoa_ref rows[] = {options, example->insert_pickup, example->stack};
    libcocoa_ref body = libcocoa_stack_create(true, 12, rows, 3);
    libcocoa_window_layout(example->window, body, NULL, 16, 0);
    libcocoa_release(body);
    libcocoa_release(options);
    libcocoa_release(detail);
    libcocoa_release(footer);
    libcocoa_window_center(example->window);
    libcocoa_window_focus(example->window);
}

static void shutdown(void *context)
{
    Example *example = context;
    libcocoa_release(example->window);
    libcocoa_release(example->stack);
    libcocoa_release(example->heading);
    libcocoa_release(example->gap);
    libcocoa_release(example->center);
    libcocoa_release(example->heading_last);
    libcocoa_release(example->insert_pickup);
}

int main(void)
{
    Example example = {0};
    const libcocoa_application_callbacks callbacks = {
        .quit_title = "Quit Stack Layout", .quit_after_last_window = true,
        .start = start, .shutdown = shutdown, .context = &example,
    };
    libcocoa_application_run(&callbacks);
    return EXIT_SUCCESS;
}
