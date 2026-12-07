#include <libcocoa/interface.h>
#include <libcocoa/tab_view.h>
#include <libcocoa/table_view.h>
#include <libcocoa/windows.h>

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    libcocoa_ref window;
    libcocoa_ref tabs;
} Example;

static void print_tab(void *context)
{
    Example *example = context;
    printf("Active tab: %td\n", libcocoa_tab_view_selected_index(example->tabs));
    fflush(stdout);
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
    libcocoa_release(rows);
    libcocoa_release(notes);
    if (!example->window || !example->tabs) {
        fputs("Could not create the tabbed window.\n", stderr);
        exit(EXIT_FAILURE);
    }
    libcocoa_text_log_write(editor, "Notes are retained when switching tabs.", false);
    libcocoa_ref button = libcocoa_control_button("Print Active Tab", print_tab, example);
    libcocoa_window_layout(example->window, button, example->tabs, 12, 8);
    libcocoa_release(button);
    libcocoa_window_center(example->window);
    libcocoa_window_focus(example->window);
}

static void shutdown(void *context)
{
    Example *example = context;
    libcocoa_release(example->window);
    libcocoa_release(example->tabs);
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
