#include <libcocoa/interface.h>
#include <libcocoa/windows.h>
#include <stdio.h>

typedef struct {
    libcocoa_ref window;
    libcocoa_ref status;
    libcocoa_ref panel;
    bool opening;
} demo;

static void finish(void *context, long response)
{
    demo *app = context;
    libcocoa_ref panel = app->panel;
    if (!panel) return;
    app->panel = NULL;

    const char *message = "Cancelled";
    libcocoa_ref urls = NULL;
    if (response == LIBCOCOA_PANEL_ACCEPT) {
        urls = libcocoa_file_panel_urls(panel, app->opening);
        const char *path = libcocoa_array_count(urls) ? libcocoa_url_native_path(libcocoa_array_at(urls, 0)) : NULL;
        message = path ? path : "No file URL returned";
    }
    libcocoa_control_text(app->status, message);
    puts(message);
    fflush(stdout);
    libcocoa_release(urls);
    libcocoa_release(panel);
}

static void dispose(void *context) { (void)context; }

static void begin(demo *app, bool open)
{
    if (app->panel || libcocoa_window_has_sheet(app->window)) return;
    libcocoa_ref panel = libcocoa_file_panel(open, false);
    libcocoa_ref types = libcocoa_file_types(NULL, 0);
    if (panel && types) {
        const libcocoa_ref title = libcocoa_string_from_utf8(open ? "Open a file" : "Choose a save path");
        const libcocoa_ref name = open ? NULL : libcocoa_string_from_utf8("Example.txt");
        libcocoa_file_panel_configure(panel, title, NULL, name, types);
        app->panel = panel;
        app->opening = open;
        if (libcocoa_file_panel_begin(panel, app->window, finish, dispose, app)) {
            libcocoa_release(types);
            return;
        }
        app->panel = NULL;
    }
    libcocoa_release(types);
    libcocoa_release(panel);
    libcocoa_control_text(app->status, "Could not open the sheet");
}

static void open_sheet(void *context) { begin(context, true); }
static void save_sheet(void *context) { begin(context, false); }

static void start(void *context)
{
    demo *app = context;
    app->window = libcocoa_window_create(LIBCOCOA_WINDOW_STANDARD, 440, 120, "Asynchronous File Sheets");
    app->status = libcocoa_control_label("Choose Open or Save");
    const libcocoa_ref controls[] = {
        libcocoa_control_button("Open…", open_sheet, app), libcocoa_control_button("Save…", save_sheet, app),
    };
    libcocoa_ref toolbar = libcocoa_stack_create(false, 8, controls, 2);
    libcocoa_window_layout(app->window, toolbar, app->status, 12, 8);
    libcocoa_release(toolbar);
    libcocoa_release(controls[0]);
    libcocoa_release(controls[1]);
    libcocoa_window_center(app->window);
    libcocoa_window_focus(app->window);
}

static void shutdown(void *context)
{
    demo *app = context;
    libcocoa_ref panel = app->panel;
    app->panel = NULL;
    if (panel) libcocoa_file_panel_cancel(panel);
    libcocoa_release(panel);
    libcocoa_release(app->status);
    libcocoa_release(app->window);
}

int main(void)
{
    static demo app;
    const libcocoa_application_callbacks callbacks = {
        .quit_title = "Quit File Sheets", .quit_after_last_window = true,
        .start = start, .shutdown = shutdown, .context = &app,
    };
    libcocoa_application_run(&callbacks);
    return 0;
}
