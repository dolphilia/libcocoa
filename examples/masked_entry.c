#include <libcocoa/interface.h>
#include <libcocoa/secure_entry.h>
#include <libcocoa/windows.h>

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    libcocoa_ref window;
    libcocoa_ref field;
    libcocoa_ref feedback;
} Example;

static void check_entry(void *context)
{
    Example *example = context;
    const char *value = libcocoa_string_utf8(libcocoa_secure_entry_value(example->field));
    bool entered = value && *value;
    if (entered) {
        libcocoa_secure_entry_clear(example->field);
    }
    libcocoa_control_text(example->feedback, entered ? "Entry received and cleared" : "Enter an access code");
}

static void start(void *context)
{
    Example *example = context;
    example->window = libcocoa_window_create(LIBCOCOA_WINDOW_STANDARD, 340, 110, "Masked Entry");
    example->field = libcocoa_secure_entry_create("Access Code", 170);
    example->feedback = libcocoa_control_label("");
    libcocoa_ref check = libcocoa_control_button("Check Entry", check_entry, example);
    if (!example->window || !example->field || !example->feedback || !check) {
        fputs("Could not create the entry window.\n", stderr);
        exit(EXIT_FAILURE);
    }
    const libcocoa_ref controls[] = {example->field, check};
    libcocoa_ref row = libcocoa_stack_create(false, 10, controls, 2);
    libcocoa_window_layout(example->window, row, example->feedback, 12, 8);
    libcocoa_release(row);
    libcocoa_release(check);
    libcocoa_window_minimum(example->window, 300, 90);
    libcocoa_window_center(example->window);
    libcocoa_window_focus(example->window);
    libcocoa_window_focus_view(example->window, example->field);
}

static void shutdown(void *context)
{
    Example *example = context;
    libcocoa_secure_entry_clear(example->field);
    libcocoa_release(example->window);
    libcocoa_release(example->field);
    libcocoa_release(example->feedback);
}

int main(void)
{
    Example example = {0};
    const libcocoa_application_callbacks callbacks = {
        .quit_title = "Quit Masked Entry", .quit_after_last_window = true,
        .start = start, .shutdown = shutdown, .context = &example,
    };
    libcocoa_application_run(&callbacks);
    return EXIT_SUCCESS;
}
