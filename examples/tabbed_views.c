#include <libcocoa/interface.h>
#include <libcocoa/tab_view.h>
#include <libcocoa/table_view.h>
#include <libcocoa/windows.h>

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    libcocoa_ref window;
    libcocoa_ref tabs;
    libcocoa_ref status;
} Example;

static void show_tab(void *context, size_t index)
{
    Example *example = context;
    libcocoa_control_text(example->status, index == 0 ? "Items selected" : "Notes selected");
}

static void start(void *context)
{
    Example *example = context;
    example->window = libcocoa_window_create(LIBCOCOA_WINDOW_STANDARD, 460, 240, "Tabbed Views");
    const char *const names[] = {"りんご", "Pear", "Orange"};
    libcocoa_ref rows = libcocoa_table_create(names, sizeof(names) / sizeof(names[0]));
    libcocoa_ref editor = NULL;
    libcocoa_ref notes = libcocoa_text_log("Notes", 14, 10, &editor);
    const libcocoa_tab tabs[] = {{"Items", rows}, {"Notes", notes}};
    example->tabs = libcocoa_tab_view_create(tabs, sizeof(tabs) / sizeof(tabs[0]));
    example->status = libcocoa_control_label("");
    libcocoa_release(rows);
    libcocoa_release(notes);
    if (!example->window || !example->tabs || !example->status ||
        !libcocoa_tab_view_set_selection_callback(example->tabs, show_tab, example)) {
        fputs("Could not create the tabbed window.\n", stderr);
        exit(EXIT_FAILURE);
    }
    libcocoa_text_log_write(editor, "Notes are retained when switching tabs.", false);
    show_tab(example, 0);
    libcocoa_window_layout(example->window, example->status, example->tabs, 12, 8);
    libcocoa_window_center(example->window);
    libcocoa_window_focus(example->window);
}

static void shutdown(void *context)
{
    Example *example = context;
    libcocoa_tab_view_set_selection_callback(example->tabs, NULL, NULL);
    libcocoa_release(example->window);
    libcocoa_release(example->tabs);
    libcocoa_release(example->status);
}

int main(void)
{
    Example example = {0};
    const libcocoa_application_callbacks callbacks = {
        .quit_title = "Quit Tabbed Views", .quit_after_last_window = true,
        .start = start, .shutdown = shutdown, .context = &example,
    };
    libcocoa_application_run(&callbacks);
    return EXIT_SUCCESS;
}
