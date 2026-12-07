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

static const char *const rows[] = {
    "りんご", "Pear 🍐", "Orange", "Peach", "Plum", "Cherry", "Lemon", "Lime",
    "Grapefruit", "Mandarin", "Banana", "Pineapple", "Papaya", "Pomegranate",
    "Cantaloupe", "Watermelon", "Blueberry", "Strawberry", "Raspberry", "Blackberry",
};
static const char *const replacement[] = {"Kiwi", "Mango"};

static size_t rowCount(bool replaced) {
    return replaced ? sizeof(replacement) / sizeof(replacement[0]) : sizeof(rows) / sizeof(rows[0]);
}

static void selectionChanged(void *context, ptrdiff_t row) {
    (void)context;
    printf("Selection changed: %td\n", row);
    fflush(stdout);
}

static void activateRow(void *context, size_t row) {
    Example *example = context;
    const char *const *visible = example->showingReplacement ? replacement : rows;
    printf("Activated row %zu: %s\n", row, visible[row]);
    fflush(stdout);
}

static void printSelection(void *context) {
    Example *example = context;
    size_t selected[sizeof(rows) / sizeof(rows[0])];
    size_t capacity = sizeof(selected) / sizeof(selected[0]);
    size_t count = libcocoa_table_selected_rows(example->table, selected, capacity);
    if (!count) {
        puts("No selection");
    } else {
        const char *const *visible = example->showingReplacement ? replacement : rows;
        for (size_t i = 0; i < count && i < capacity; ++i) {
            printf("Row %zu: %s\n", selected[i], visible[selected[i]]);
        }
    }
    fflush(stdout);
}

static void replaceRows(void *context) {
    Example *example = context;
    const char *const *next = example->showingReplacement ? rows : replacement;
    size_t count = rowCount(!example->showingReplacement);
    if (libcocoa_table_replace_rows(example->table, next, count)) {
        example->showingReplacement = !example->showingReplacement;
    }
}

static void revealLastRow(void *context) {
    Example *example = context;
    libcocoa_table_reveal_row(example->table, (ptrdiff_t)rowCount(example->showingReplacement) - 1);
}

static void start(void *context) {
    Example *example = context;
    example->table = libcocoa_table_create(rows, rowCount(false));
    if (example->table == NULL || !libcocoa_table_set_multiple_selection(example->table, true) ||
        !libcocoa_table_set_column_title(example->table, "Fruit")) {
        fputs("Could not create the table. macOS 10.12 or later is required.\n", stderr);
        exit(EXIT_FAILURE);
    }
    libcocoa_table_set_selection_callback(example->table, selectionChanged, NULL);
    libcocoa_table_set_activation_callback(example->table, activateRow, example);
    example->window = libcocoa_window_create(LIBCOCOA_WINDOW_STANDARD, 420, 220, "Table Rows");
    const libcocoa_ref buttons[] = {
        libcocoa_control_button("Print Selection", printSelection, example),
        libcocoa_control_button("Replace Rows", replaceRows, example),
        libcocoa_control_button("Last Row", revealLastRow, example),
    };
    libcocoa_ref toolbar = libcocoa_stack_create(false, 8, buttons, sizeof(buttons) / sizeof(buttons[0]));
    libcocoa_window_layout(example->window, toolbar, example->table, 12, 8);
    libcocoa_release(toolbar);
    for (size_t i = 0; i < sizeof(buttons) / sizeof(buttons[0]); ++i) {
        libcocoa_release(buttons[i]);
    }
    libcocoa_window_center(example->window);
    libcocoa_window_focus(example->window);
}

static void shutdown(void *context) {
    Example *example = context;
    libcocoa_table_set_selection_callback(example->table, NULL, NULL);
    libcocoa_table_set_activation_callback(example->table, NULL, NULL);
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
