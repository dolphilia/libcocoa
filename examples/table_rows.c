#include <libcocoa/interface.h>
#include <libcocoa/table_view.h>
#include <libcocoa/windows.h>

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    libcocoa_ref window;
    libcocoa_ref table;
} Example;

static const char *const rows[] = {"りんご", "Pear 🍐", "Orange", "Peach"};

static void printSelection(void *context) {
    Example *example = context;
    ptrdiff_t row = libcocoa_table_selected_row(example->table);
    if (row < 0) {
        puts("No selection");
    } else {
        printf("Row %td: %s\n", row, rows[row]);
    }
    fflush(stdout);
}

static void start(void *context) {
    Example *example = context;
    example->table = libcocoa_table_create(rows, sizeof(rows) / sizeof(rows[0]));
    if (example->table == NULL) {
        fputs("Could not create the table. macOS 10.12 or later is required.\n", stderr);
        exit(EXIT_FAILURE);
    }
    example->window = libcocoa_window_create(LIBCOCOA_WINDOW_STANDARD, 360, 220, "Table Rows");
    libcocoa_ref button = libcocoa_control_button("Print Selection", printSelection, example);
    libcocoa_window_layout(example->window, button, example->table, 12, 8);
    libcocoa_release(button);
    libcocoa_window_center(example->window);
    libcocoa_window_focus(example->window);
}

static void shutdown(void *context) {
    Example *example = context;
    libcocoa_release(example->window);
    libcocoa_release(example->table);
}

int main(void) {
    Example example = {0};
    const libcocoa_application_callbacks callbacks = {
        .quit_title = "Quit Table Rows", .quit_after_last_window = true,
        .start = start, .shutdown = shutdown, .context = &example,
    };
    libcocoa_application_run(&callbacks);
    return EXIT_SUCCESS;
}
