#include <libcocoa/interface.h>
#include <libcocoa/windows.h>

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    libcocoa_ref window;
    libcocoa_ref label;
    libcocoa_ref selectable;
} Example;

static void set_selectable(void *context)
{
    Example *example = context;
    libcocoa_label_set_selectable(example->label, libcocoa_checkbox_checked(example->selectable));
}

static void start(void *context)
{
    Example *example = context;
    example->window = libcocoa_window_create(LIBCOCOA_WINDOW_STANDARD, 355, 150, "Label Options");
    example->label = libcocoa_control_label("Reference: AX-4812");
    example->selectable = libcocoa_control_checkbox("Selectable Reference", false, set_selectable, example);
    if (!example->window || !example->label || !example->selectable) {
        fputs("Could not create the label window.\n", stderr);
        exit(EXIT_FAILURE);
    }
    const libcocoa_ref controls[] = {example->selectable};
    libcocoa_ref options = libcocoa_stack_create(false, 8, controls, sizeof(controls) / sizeof(controls[0]));
    const libcocoa_ref header_items[] = {options, example->label};
    libcocoa_ref header = libcocoa_stack_create(true, 8, header_items, 2);
    libcocoa_window_layout(example->window, header, NULL, 12, 8);
    libcocoa_release(header);
    libcocoa_release(options);
    libcocoa_window_center(example->window);
    libcocoa_window_focus(example->window);
}

static void shutdown(void *context)
{
    Example *example = context;
    libcocoa_release(example->window);
    libcocoa_release(example->label);
    libcocoa_release(example->selectable);
}

int main(void)
{
    Example example = {0};
    const libcocoa_application_callbacks callbacks = {
        .quit_title = "Quit Label Options", .quit_after_last_window = true,
        .start = start, .shutdown = shutdown, .context = &example,
    };
    libcocoa_application_run(&callbacks);
    return EXIT_SUCCESS;
}
