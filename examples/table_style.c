#include <libcocoa/interface.h>
#include <libcocoa/table_view.h>
#include <libcocoa/windows.h>

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    libcocoa_ref window;
    libcocoa_ref table;
    libcocoa_ref roomy;
} Example;

static void updateHeight(void *context)
{
    Example *example = context;
    libcocoa_table_set_row_height(example->table, libcocoa_checkbox_checked(example->roomy) ? 34 : 20);
}

static void start(void *context)
{
    Example *example = context;
    const char *const rows[] = {"Mercury", "Venus", "Earth", "Mars", "Jupiter", "Saturn", "Uranus", "Neptune"};
    example->window = libcocoa_window_create(LIBCOCOA_WINDOW_STANDARD, 380, 300, "Planet List");
    example->table = libcocoa_table_create(rows, sizeof(rows) / sizeof(rows[0]));
    example->roomy = libcocoa_control_checkbox("Roomy Rows", false, updateHeight, example);
    if (!example->window || !example->table || !example->roomy ||
        !libcocoa_table_set_column_title(example->table, "Planet") ||
        !libcocoa_table_set_row_height(example->table, 20)) {
        fputs("Could not create the planet list.\n", stderr);
        exit(EXIT_FAILURE);
    }
    libcocoa_window_layout(example->window, example->roomy, example->table, 12, 8);
    libcocoa_window_minimum(example->window, 340, 200);
    libcocoa_window_center(example->window);
    libcocoa_window_focus(example->window);
}

static void shutdown(void *context)
{
    Example *example = context;
    libcocoa_release(example->roomy);
    libcocoa_release(example->window);
    libcocoa_release(example->table);
}

int main(void)
{
    Example example = {0};
    const libcocoa_application_callbacks callbacks = {
        .quit_title = "Quit Planet List", .quit_after_last_window = true,
        .start = start, .shutdown = shutdown, .context = &example,
    };
    libcocoa_application_run(&callbacks);
    return EXIT_SUCCESS;
}
