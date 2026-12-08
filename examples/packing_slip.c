#include <libcocoa/grid_view.h>
#include <libcocoa/interface.h>
#include <libcocoa/windows.h>

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    libcocoa_ref window;
    libcocoa_ref grid;
    libcocoa_ref north;
    libcocoa_ref south;
    libcocoa_ref alternate;
} Example;

static void change_station(void *context)
{
    Example *example = context;
    libcocoa_ref station = libcocoa_checkbox_checked(example->alternate) ? example->south : example->north;
    libcocoa_grid_cell_set_view(example->grid, 2, 1, station);
}

static void start(void *context)
{
    Example *example = context;
    example->window = libcocoa_window_create(LIBCOCOA_WINDOW_STANDARD, 415, 210, "Packing Slip");
    example->north = libcocoa_control_label("North Dock");
    example->south = libcocoa_control_label("South Dock");
    example->alternate = libcocoa_control_checkbox("Use Alternate Station", false, change_station, example);
    const libcocoa_ref cells[] = {
        libcocoa_control_label("Item"), libcocoa_control_label("Replacement filter kit"),
        libcocoa_control_label("Quantity"), libcocoa_control_label("12"),
        libcocoa_control_label("Station"), example->north,
    };
    example->grid = libcocoa_grid_create(3, 2, cells, 10, 16);
    if (!example->window || !example->grid || !example->south || !example->alternate) {
        fputs("Could not create the packing slip.\n", stderr);
        exit(EXIT_FAILURE);
    }

    const libcocoa_ref rows[] = {example->alternate, example->grid};
    libcocoa_ref body = libcocoa_stack_create(true, 12, rows, 2);
    libcocoa_window_layout(example->window, body, NULL, 20, 0);
    libcocoa_release(body);
    for (size_t i = 0; i < 5; ++i) {
        libcocoa_release(cells[i]);
    }
    libcocoa_window_center(example->window);
    libcocoa_window_focus(example->window);
}

static void shutdown(void *context)
{
    Example *example = context;
    libcocoa_release(example->window);
    libcocoa_release(example->grid);
    libcocoa_release(example->north);
    libcocoa_release(example->south);
    libcocoa_release(example->alternate);
}

int main(void)
{
    Example example = {0};
    const libcocoa_application_callbacks callbacks = {
        .quit_title = "Quit Packing Slip", .quit_after_last_window = true,
        .start = start, .shutdown = shutdown, .context = &example,
    };
    libcocoa_application_run(&callbacks);
    return EXIT_SUCCESS;
}
