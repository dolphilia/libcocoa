#include <libcocoa/interface.h>
#include <libcocoa/split_view.h>
#include <libcocoa/table_view.h>
#include <libcocoa/windows.h>

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    libcocoa_ref window;
    libcocoa_ref split;
    libcocoa_ref table;
    libcocoa_ref editor;
} Example;

static const char *const rows[] = {"りんご", "梨", "Orange"};
static const char *const details[] = {
    "Apples are harvested in autumn.",
    "Pears can be crisp or soft.",
    "Oranges are a citrus fruit.",
};

static void show_details(void *context, ptrdiff_t row)
{
    Example *example = context;
    const char *text = row < 0 ? "Select a row to see its details." : details[row];
    libcocoa_text_log_write(example->editor, text, false);
}

static void center_divider(void *context)
{
    Example *example = context;
    libcocoa_split_view_set_divider_fraction(example->split, 0.5);
}

static void start(void *context)
{
    Example *example = context;
    example->window = libcocoa_window_create(LIBCOCOA_WINDOW_STANDARD, 540, 260, "Split Details");
    example->table = libcocoa_table_create(rows, sizeof(rows) / sizeof(rows[0]));
    libcocoa_ref log = libcocoa_text_log("Item Details", 14, 10, &example->editor);
    example->split = libcocoa_split_view_create(example->table, log, true);
    libcocoa_release(log);
    if (!example->window || !example->split) {
        fputs("Could not create the split window.\n", stderr);
        exit(EXIT_FAILURE);
    }
    libcocoa_table_set_selection_callback(example->table, show_details, example);
    show_details(example, -1);
    libcocoa_ref button = libcocoa_control_button("Center Divider", center_divider, example);
    libcocoa_window_layout(example->window, button, example->split, 12, 8);
    libcocoa_release(button);
    libcocoa_window_center(example->window);
    libcocoa_window_set_frame_autosave_name(example->window, "SplitDetailsWindow");
    libcocoa_window_focus(example->window);
    libcocoa_split_view_set_autosave_name(example->split, "SplitDetails");
}

static void shutdown(void *context)
{
    Example *example = context;
    libcocoa_table_set_selection_callback(example->table, NULL, NULL);
    libcocoa_release(example->window);
    libcocoa_release(example->split);
    libcocoa_release(example->table);
}

int main(void)
{
    Example example = {0};
    const libcocoa_application_callbacks callbacks = {
        .quit_title = "Quit Split Details", .quit_after_last_window = true,
        .start = start, .shutdown = shutdown, .context = &example,
    };
    libcocoa_application_run(&callbacks);
    return EXIT_SUCCESS;
}
