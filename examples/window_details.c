#include <libcocoa/appkit/view.h>
#include <libcocoa/interface.h>
#include <libcocoa/popover.h>
#include <libcocoa/views.h>
#include <libcocoa/windows.h>

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    libcocoa_ref window;
    libcocoa_ref anchor;
    libcocoa_ref panel;
    libcocoa_ref message;
} Example;

static void hide_details(void *context)
{
    Example *example = context;
    libcocoa_popover_close(example->panel);
}

static void show_details(void *context)
{
    Example *example = context;
    libcocoa_window_metrics metrics = libcocoa_window_get_metrics(example->window);
    char text[96];
    snprintf(text, sizeof(text), "Content size: %.0f × %.0f pt", metrics.width, metrics.height);
    libcocoa_control_text(example->message, text);
    libcocoa_popover_show(example->panel, example->anchor);
}

static void start(void *context)
{
    Example *example = context;
    example->window = libcocoa_window_create(LIBCOCOA_WINDOW_STANDARD, 340, 150, "Window Details");
    example->anchor = libcocoa_control_button("Details", show_details, example);
    example->message = libcocoa_control_label("");
    libcocoa_ref content = libcocoa_view_create(0, 0, 250, 90);
    libcocoa_ref close = libcocoa_control_button("Close Details", hide_details, example);
    NSView_setFrame((id)example->message, CGRectMake(12, 52, 226, 22));
    NSView_setFrame((id)close, CGRectMake(12, 12, 116, 28));
    libcocoa_view_attach(example->message, content);
    libcocoa_view_attach(close, content);
    example->panel = libcocoa_popover_create(content, 250, 90);
    libcocoa_release(close);
    libcocoa_release(content);
    if (!example->window || !example->anchor || !example->panel) {
        fputs("Could not create the details popover.\n", stderr);
        exit(EXIT_FAILURE);
    }

    libcocoa_window_layout(example->window, example->anchor, NULL, 12, 8);
    libcocoa_window_center(example->window);
    libcocoa_window_focus(example->window);
}

static void shutdown(void *context)
{
    Example *example = context;
    libcocoa_popover_close(example->panel);
    libcocoa_release(example->panel);
    libcocoa_release(example->window);
    libcocoa_release(example->anchor);
    libcocoa_release(example->message);
}

int main(void)
{
    Example example = {0};
    const libcocoa_application_callbacks callbacks = {
        .quit_title = "Quit Window Details", .quit_after_last_window = true,
        .start = start, .shutdown = shutdown, .context = &example,
    };
    libcocoa_application_run(&callbacks);
    return EXIT_SUCCESS;
}
