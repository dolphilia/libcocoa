#include <libcocoa/interface.h>
#include <libcocoa/table_view.h>
#include <libcocoa/windows.h>

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    libcocoa_ref window;
    libcocoa_ref table;
    libcocoa_ref roomy;
    libcocoa_ref stripes;
    libcocoa_ref separators;
    libcocoa_ref gaps;
    libcocoa_ref highlight;
    libcocoa_ref selected;
} Example;

static void updateHeight(void *context)
{
    Example *example = context;
    libcocoa_table_set_row_height(example->table, libcocoa_checkbox_checked(example->roomy) ? 34 : 20);
}

static void updateStripes(void *context)
{
    Example *example = context;
    libcocoa_table_set_alternating_rows(example->table, libcocoa_checkbox_checked(example->stripes));
}

static void updateSeparators(void *context)
{
    Example *example = context;
    bool shown = libcocoa_checkbox_checked(example->separators);
    libcocoa_table_set_row_separators(example->table,
        shown ? LIBCOCOA_TABLE_SOLID_SEPARATORS : LIBCOCOA_TABLE_NO_SEPARATORS);
}

static void updateSpacing(void *context)
{
    Example *example = context;
    libcocoa_table_set_row_spacing(example->table, libcocoa_checkbox_checked(example->gaps) ? 6 : 0);
}

static void updateHighlight(void *context)
{
    Example *example = context;
    libcocoa_table_set_selection_highlight(example->table, libcocoa_checkbox_checked(example->highlight));
}

static void selectionChanged(void *context, ptrdiff_t row)
{
    Example *example = context;
    libcocoa_ref name = row < 0 ? NULL : libcocoa_table_copy_row_text(example->table, (size_t)row);
    const char *text = name ? libcocoa_string_utf8(name) : NULL;
    char summary[60];
    if (text) snprintf(summary, sizeof(summary), "Selected: %s", text);
    libcocoa_control_text(example->selected, text ? summary : "No selection");
    libcocoa_release(name);
}

static void start(void *context)
{
    Example *example = context;
    const char *const rows[] = {"Mercury", "Venus", "Earth", "Mars", "Jupiter", "Saturn", "Uranus", "Neptune"};
    example->window = libcocoa_window_create(LIBCOCOA_WINDOW_STANDARD, 540, 300, "Planet List");
    example->table = libcocoa_table_create(rows, sizeof(rows) / sizeof(rows[0]));
    example->roomy = libcocoa_control_checkbox("Roomy Rows", false, updateHeight, example);
    example->stripes = libcocoa_control_checkbox("Alternate Row Colors", true, updateStripes, example);
    example->separators = libcocoa_control_checkbox("Row Separators", false, updateSeparators, example);
    example->gaps = libcocoa_control_checkbox("Row Gaps", false, updateSpacing, example);
    example->highlight = libcocoa_control_checkbox("Highlight Selection", true, updateHighlight, example);
    example->selected = libcocoa_control_label("No selection");
    if (!example->window || !example->table || !example->roomy || !example->stripes || !example->separators ||
        !example->gaps || !libcocoa_table_set_row_spacing(example->table, 0) ||
        !example->highlight || !example->selected ||
        !libcocoa_table_set_selection_callback(example->table, selectionChanged, example) ||
        !libcocoa_table_set_column_title(example->table, "Planet") ||
        !libcocoa_table_set_row_height(example->table, 20) ||
        !libcocoa_table_set_alternating_rows(example->table, true)) {
        fputs("Could not create the planet list.\n", stderr);
        exit(EXIT_FAILURE);
    }
    const libcocoa_ref controls[] = {example->roomy, example->stripes, example->separators, example->gaps};
    libcocoa_ref toolbar = libcocoa_stack_create(false, 8, controls, sizeof(controls) / sizeof(controls[0]));
    const libcocoa_ref selection[] = {example->highlight, example->selected};
    libcocoa_ref selection_bar = libcocoa_stack_create(false, 8, selection, 2);
    const libcocoa_ref rows_of_controls[] = {toolbar, selection_bar};
    libcocoa_ref header = libcocoa_stack_create(true, 8, rows_of_controls, 2);
    libcocoa_window_layout(example->window, header, example->table, 12, 8);
    libcocoa_release(header);
    libcocoa_release(selection_bar);
    libcocoa_release(toolbar);
    libcocoa_window_minimum(example->window, 520, 200);
    libcocoa_window_center(example->window);
    libcocoa_window_focus(example->window);
}

static void shutdown(void *context)
{
    Example *example = context;
    libcocoa_table_set_selection_callback(example->table, NULL, NULL);
    libcocoa_release(example->roomy);
    libcocoa_release(example->stripes);
    libcocoa_release(example->separators);
    libcocoa_release(example->gaps);
    libcocoa_release(example->highlight);
    libcocoa_release(example->selected);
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
