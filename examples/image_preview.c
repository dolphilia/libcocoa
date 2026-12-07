#include <libcocoa/image_view.h>
#include <libcocoa/interface.h>
#include <libcocoa/views.h>
#include <libcocoa/windows.h>

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    const char *path;
    libcocoa_ref window;
} Example;

static void start(void *context)
{
    Example *example = context;
    libcocoa_ref path = libcocoa_string_from_utf8(example->path);
    libcocoa_ref url = path ? libcocoa_url_from_path(path) : NULL;
    libcocoa_ref preview = libcocoa_image_view_create();
    if (!url || !libcocoa_image_view_set_file(preview, url)) {
        fprintf(stderr, "Could not open image: %s\n", example->path);
        libcocoa_release(preview);
        exit(EXIT_FAILURE);
    }

    example->window = libcocoa_window_create(LIBCOCOA_WINDOW_STANDARD, 420, 270, "Image Preview");
    if (!example->window) {
        fputs("Could not create the image window.\n", stderr);
        libcocoa_release(preview);
        exit(EXIT_FAILURE);
    }
    libcocoa_view_attach_fill(preview, libcocoa_window_content(example->window));
    libcocoa_release(preview);
    libcocoa_window_center(example->window);
    libcocoa_window_focus(example->window);
}

static void shutdown(void *context)
{
    Example *example = context;
    libcocoa_release(example->window);
}

int main(int argc, char **argv)
{
    if (argc != 2 || argv[1][0] == '\0') {
        fprintf(stderr, "Usage: %s IMAGE_PATH\n", argv[0]);
        return EXIT_FAILURE;
    }
    Example example = {.path = argv[1]};
    const libcocoa_application_callbacks callbacks = {
        .quit_title = "Quit Image Preview", .quit_after_last_window = true,
        .start = start, .shutdown = shutdown, .context = &example,
    };
    libcocoa_application_run(&callbacks);
    return EXIT_SUCCESS;
}
