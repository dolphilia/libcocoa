#include <libcocoa/interface.h>
#include <libcocoa/popup_button.h>
#include <libcocoa/windows.h>

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    libcocoa_ref window;
    libcocoa_ref popup;
} Example;

static void print_choice(void *context)
{
    Example *example = context;
    const char *title = libcocoa_popup_button_selected_title(example->popup);
    if (title) {
        printf("Choice %td: %s\n", libcocoa_popup_button_selected_index(example->popup), title);
    } else {
        puts("No choice");
    }
    fflush(stdout);
}

static void start(void *context)
{
    Example *example = context;
    const char *titles[] = {"抹茶", "Coffee", "抹茶"};
    example->window = libcocoa_window_create(LIBCOCOA_WINDOW_STANDARD, 340, 130, "Pop-up Choices");
    example->popup = libcocoa_popup_button_create(titles, sizeof(titles) / sizeof(titles[0]));
    if (!example->window || !example->popup) {
        fputs("Could not create the pop-up window.\n", stderr);
        exit(EXIT_FAILURE);
    }
    libcocoa_ref print = libcocoa_control_button("Print Choice", print_choice, example);
    const libcocoa_ref items[] = {example->popup, print};
    libcocoa_ref row = libcocoa_stack_create(false, 8, items, 2);
    libcocoa_window_layout(example->window, row, NULL, 12, 8);
    libcocoa_release(row);
    libcocoa_release(print);
    libcocoa_window_center(example->window);
    libcocoa_window_focus(example->window);
}

static void shutdown(void *context)
{
    Example *example = context;
    libcocoa_release(example->window);
    libcocoa_release(example->popup);
}

int main(void)
{
    Example example = {0};
    const libcocoa_application_callbacks callbacks = {
        .quit_title = "Quit Choices", .quit_after_last_window = true,
        .start = start, .shutdown = shutdown, .context = &example,
    };
    libcocoa_application_run(&callbacks);
    return EXIT_SUCCESS;
}
