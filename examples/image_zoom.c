#include <libcocoa/image_view.h>
#include <libcocoa/interface.h>
#include <libcocoa/scroll_view.h>
#include <libcocoa/views.h>
#include <libcocoa/windows.h>

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    const char *path;
    libcocoa_ref window;
    libcocoa_ref scroll;
} Example;

static void zoom_in(void *context)
{
    Example *example = context;
    double current = libcocoa_scroll_view_magnification(example->scroll);
    libcocoa_scroll_view_set_magnification(example->scroll, fmin(current * 2, 4));
}

static void reset_zoom(void *context)
{
    Example *example = context;
    libcocoa_scroll_view_set_magnification(example->scroll, 1);
}

static void start(void *context)
{
    Example *example = context;
    libcocoa_ref path = libcocoa_string_from_utf8(example->path);
    libcocoa_ref file = path ? libcocoa_url_from_path(path) : NULL;
    libcocoa_ref image = libcocoa_image_view_create();
    if (!file || !libcocoa_image_view_set_file(image, file)) {
        fputs("Could not load the image.\n", stderr);
        libcocoa_release(image);
        exit(EXIT_FAILURE);
    }
    libcocoa_ref document = libcocoa_view_create(0, 0, 480, 320);
    if (document) {
        libcocoa_view_attach_fill(image, document);
        example->scroll = libcocoa_scroll_view_create(document, true, true);
    }
    libcocoa_release(document);
    libcocoa_release(image);

    example->window = libcocoa_window_create(LIBCOCOA_WINDOW_STANDARD, 510, 370, "Image Zoom");
    libcocoa_ref zoom = libcocoa_control_button("Zoom In", zoom_in, example);
    libcocoa_ref reset = libcocoa_control_button("Reset Zoom", reset_zoom, example);
    if (!example->window || !zoom || !reset ||
        !libcocoa_scroll_view_enable_magnification(example->scroll, 0.5, 4)) {
        fputs("Could not create the zoom window.\n", stderr);
        exit(EXIT_FAILURE);
    }
    const libcocoa_ref controls[] = {zoom, reset};
    libcocoa_ref toolbar = libcocoa_stack_create(false, 8, controls, 2);
    libcocoa_window_layout(example->window, toolbar, example->scroll, 12, 8);
    libcocoa_release(toolbar);
    libcocoa_release(zoom);
    libcocoa_release(reset);
    libcocoa_window_minimum(example->window, 240, 160);
    libcocoa_window_center(example->window);
    libcocoa_window_focus(example->window);
}

static void shutdown(void *context)
{
    Example *example = context;
    libcocoa_release(example->window);
    libcocoa_release(example->scroll);
}

int main(int argc, char **argv)
{
    if (argc != 2 || !argv[1][0]) {
        fputs("Usage: image_zoom IMAGE_PATH\n", stderr);
        return EXIT_FAILURE;
    }
    Example example = {.path = argv[1]};
    const libcocoa_application_callbacks callbacks = {
        .quit_title = "Quit Image Zoom", .quit_after_last_window = true,
        .start = start, .shutdown = shutdown, .context = &example,
    };
    libcocoa_application_run(&callbacks);
    return EXIT_SUCCESS;
}
