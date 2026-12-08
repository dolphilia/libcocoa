#include <libcocoa/interface.h>
#include <libcocoa/windows.h>

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    libcocoa_ref window;
    libcocoa_ref stack;
    libcocoa_ref heading;
    libcocoa_ref gap;
} Example;

static void change_gap(void *context)
{
    Example *example = context;
    double points = libcocoa_checkbox_checked(example->gap) ? 26 : LIBCOCOA_STACK_DEFAULT_SPACING;
    libcocoa_stack_set_spacing_after(example->stack, example->heading, points);
}

static void start(void *context)
{
    Example *example = context;
    example->window = libcocoa_window_create(LIBCOCOA_WINDOW_STANDARD, 385, 180, "Stack Layout");
    example->heading = libcocoa_control_label("Shipment Details");
    libcocoa_ref detail = libcocoa_control_label("Packing items for the afternoon pickup.");
    libcocoa_ref footer = libcocoa_control_label("Tracking updates appear here.");
    example->gap = libcocoa_control_checkbox("Space After Heading", false, change_gap, example);
    if (!example->window || !example->heading || !detail || !footer || !example->gap) {
        fputs("Could not create the stack layout window.\n", stderr);
        exit(EXIT_FAILURE);
    }

    const libcocoa_ref content[] = {example->heading, detail, footer};
    example->stack = libcocoa_stack_create(true, 8, content, 3);
    const libcocoa_ref rows[] = {example->gap, example->stack};
    libcocoa_ref body = libcocoa_stack_create(true, 12, rows, 2);
    libcocoa_window_layout(example->window, body, NULL, 16, 0);
    libcocoa_release(body);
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
