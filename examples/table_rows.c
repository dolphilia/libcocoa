#include <libcocoa/interface.h>
#include <libcocoa/table_view.h>
#include <libcocoa/windows.h>

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    libcocoa_ref window;
    libcocoa_ref table;
    bool showingReplacement;
} Example;

static const char *const rows[] = {"りんご", "Pear 🍐", "Orange", "Peach"};
static const char *const replacement[] = {"Kiwi", "Mango"};

static void selectionChanged(void *context, ptrdiff_t row) {
    (void)context;
    printf("Selection changed: %td\n", row);
    fflush(stdout);
}

static void printSelection(void *context) {
    Example *example = context;
    ptrdiff_t row = libcocoa_table_selected_row(example->table);
    if (row < 0) {
        puts("No selection");
    } else {
        const char *const *visible = example->showingReplacement ? replacement : rows;
        printf("Row %td: %s\n", row, visible[row]);
    }
    fflush(stdout);
}

static void replaceRows(void *context) {
    Example *example = context;
    const char *const *next = example->showingReplacement ? rows : replacement;
    size_t count = example->showingReplacement ? sizeof(rows) / sizeof(rows[0])
                                                : sizeof(replacement) / sizeof(replacement[0]);
    if (libcocoa_table_replace_rows(example->table, next, count)) {
        example->showingReplacement = !example->showingReplacement;
    }
}

static void start(void *context) {
    Example *example = context;
    example->table = libcocoa_table_create(rows, sizeof(rows) / sizeof(rows[0]));
    if (example->table == NULL) {
        fputs("Could not create the table. macOS 10.12 or later is required.\n", stderr);
        exit(EXIT_FAILURE);
    }
    libcocoa_table_set_selection_callback(example->table, selectionChanged, NULL);
    example->window = libcocoa_window_create(LIBCOCOA_WINDOW_STANDARD, 360, 220, "Table Rows");
    const libcocoa_ref buttons[] = {
        libcocoa_control_button("Print Selection", printSelection, example),
        libcocoa_control_button("Replace Rows", replaceRows, example),
    };
    libcocoa_ref toolbar = libcocoa_stack_create(false, 8, buttons, 2);
    libcocoa_window_layout(example->window, toolbar, example->table, 12, 8);
    libcocoa_release(toolbar);
    libcocoa_release(buttons[0]);
    libcocoa_release(buttons[1]);
    libcocoa_window_center(example->window);
    libcocoa_window_focus(example->window);
}

static void shutdown(void *context) {
    Example *example = context;
    libcocoa_table_set_selection_callback(example->table, NULL, NULL);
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
