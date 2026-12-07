#include <libcocoa/context_menu.h>
#include <libcocoa/image_view.h>
#include <libcocoa/interface.h>
#include <libcocoa/segmented_control.h>
#include <libcocoa/windows.h>
#include <libcocoa/workspace.h>

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    const char *path;
    libcocoa_ref window;
    libcocoa_ref file;
    libcocoa_ref preview;
    libcocoa_ref scaling;
    libcocoa_ref frame;
} Example;

static void reveal(void *context)
{
    Example *example = context;
    libcocoa_ref urls = libcocoa_array_create(&example->file, 1);
    if (!libcocoa_workspace_reveal_file_urls(urls)) {
        fputs("Could not request Finder selection.\n", stderr);
    }
}

static void change_scaling(void *context)
{
    Example *example = context;
    bool actual = libcocoa_segmented_control_selection(example->scaling) == 1;
    libcocoa_image_view_set_scaling(example->preview,
        actual ? LIBCOCOA_IMAGE_SCALE_ACTUAL_SIZE : LIBCOCOA_IMAGE_SCALE_FIT);
}

static void fit_image(void *context)
{
    Example *example = context;
    libcocoa_segmented_control_select(example->scaling, 0);
    change_scaling(example);
}

static void show_actual_size(void *context)
{
    Example *example = context;
    libcocoa_segmented_control_select(example->scaling, 1);
    change_scaling(example);
}

static void change_frame(void *context)
{
    Example *example = context;
    libcocoa_image_view_set_frame_style(example->preview, libcocoa_checkbox_checked(example->frame)
        ? LIBCOCOA_IMAGE_FRAME_PHOTO : LIBCOCOA_IMAGE_FRAME_NONE);
}

static void start(void *context)
{
    Example *example = context;
    libcocoa_ref path = libcocoa_string_from_utf8(example->path);
    libcocoa_ref url = path ? libcocoa_url_from_path(path) : NULL;
    example->preview = libcocoa_image_view_create();
    if (!url || !libcocoa_image_view_set_file(example->preview, url)) {
        fprintf(stderr, "Could not open image: %s\n", example->path);
        libcocoa_release(example->preview);
        exit(EXIT_FAILURE);
    }

    example->window = libcocoa_window_create(LIBCOCOA_WINDOW_STANDARD, 420, 270, "Image Preview");
    libcocoa_ref button = libcocoa_control_button("Show in Finder", reveal, example);
    const char *modes[] = {"Fit", "Actual Size"};
    example->scaling = libcocoa_segmented_control_create(modes, 2);
    example->frame = libcocoa_control_checkbox("Photo Frame", false, change_frame, example);
    if (!button || !example->frame || !libcocoa_window_set_represented_file(example->window, url) ||
        !libcocoa_segmented_control_set_callback(example->scaling, change_scaling, example)) {
        fputs("Could not create the image window.\n", stderr);
        libcocoa_release(example->preview);
        exit(EXIT_FAILURE);
    }
    const libcocoa_context_menu_item menu_items[] = {
        {"Fit", fit_image, example}, {"Actual Size", show_actual_size, example},
    };
    libcocoa_ref menu = libcocoa_context_menu_create(menu_items, 2);
    if (!menu || !libcocoa_view_set_context_menu(example->preview, menu)) {
        fputs("Could not create the image menu.\n", stderr);
        exit(EXIT_FAILURE);
    }
    libcocoa_release(menu);
    example->file = libcocoa_retain(url);
    const libcocoa_ref actions[] = {button, example->scaling, example->frame};
    libcocoa_ref toolbar = libcocoa_stack_create(false, 10, actions, 3);
    libcocoa_window_layout(example->window, toolbar, example->preview, 12, 8);
    libcocoa_release(toolbar);
    libcocoa_release(button);
    libcocoa_window_minimum(example->window, 360, 120);
    libcocoa_window_center(example->window);
    libcocoa_window_focus(example->window);
}

static void shutdown(void *context)
{
    Example *example = context;
    libcocoa_segmented_control_set_callback(example->scaling, NULL, NULL);
    libcocoa_view_set_context_menu(example->preview, NULL);
    libcocoa_release(example->window);
    libcocoa_release(example->file);
    libcocoa_release(example->preview);
    libcocoa_release(example->scaling);
    libcocoa_release(example->frame);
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
