#include <libcocoa/interface.h>
#include <libcocoa/popup_button.h>
#include <libcocoa/windows.h>

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    libcocoa_ref window;
    libcocoa_ref popup;
    libcocoa_ref coffee;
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

static void change_coffee(void *context)
{
    Example *example = context;
    bool available = libcocoa_checkbox_checked(example->coffee);
    if (!available && libcocoa_popup_button_selected_index(example->popup) == 1) {
        libcocoa_popup_button_select(example->popup, 0);
    }
    libcocoa_popup_button_set_item_enabled(example->popup, 1, available);
}

static void start(void *context)
{
    Example *example = context;
    const char *titles[] = {"抹茶", "Coffee", "抹茶"};
    example->window = libcocoa_window_create(LIBCOCOA_WINDOW_STANDARD, 340, 130, "Pop-up Choices");
    example->popup = libcocoa_popup_button_create(titles, sizeof(titles) / sizeof(titles[0]));
    example->coffee = libcocoa_control_checkbox("Coffee Available", true, change_coffee, example);
    if (!example->window || !example->popup || !example->coffee) {
        fputs("Could not create the pop-up window.\n", stderr);
        exit(EXIT_FAILURE);
    }
    libcocoa_ref print = libcocoa_control_button("Print Choice", print_choice, example);
    const libcocoa_ref items[] = {example->popup, print, example->coffee};
    libcocoa_ref row = libcocoa_stack_create(false, 8, items, 3);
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
    libcocoa_release(example->coffee);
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
