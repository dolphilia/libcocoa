#include <libcocoa/grid_view.h>
#include <libcocoa/interface.h>
#include <libcocoa/windows.h>

#include <stdio.h>
#include <stdlib.h>

static void start(void *context)
{
    libcocoa_ref *window = context;
    *window = libcocoa_window_create(LIBCOCOA_WINDOW_STANDARD, 340, 150, "Contact Form");
    const libcocoa_ref cells[] = {
        libcocoa_control_label("Name"), libcocoa_control_entry("Your name", 170),
        libcocoa_control_label("Email address"), libcocoa_control_entry("name@example.com", 170),
    };
    libcocoa_ref grid = libcocoa_grid_create(2, 2, cells, 10, 12);
    if (!*window || !grid) {
        fputs("Could not create the contact form.\n", stderr);
        exit(EXIT_FAILURE);
    }
    libcocoa_window_layout(*window, grid, NULL, 12, 0);
    for (size_t i = 0; i < sizeof(cells) / sizeof(cells[0]); ++i) {
        libcocoa_release(cells[i]);
    }
    libcocoa_release(grid);
    libcocoa_window_minimum(*window, 310, 110);
    libcocoa_window_center(*window);
    libcocoa_window_focus(*window);
}

static void shutdown(void *context)
{
    libcocoa_release(*(libcocoa_ref *)context);
}

int main(void)
{
    libcocoa_ref window = NULL;
    const libcocoa_application_callbacks callbacks = {
        .quit_title = "Quit Contact Form", .quit_after_last_window = true,
        .start = start, .shutdown = shutdown, .context = &window,
    };
    libcocoa_application_run(&callbacks);
    return EXIT_SUCCESS;
}
