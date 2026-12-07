#include <libcocoa/interface.h>
#include <libcocoa/text_editor.h>
#include <libcocoa/windows.h>

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    const char *path;
    libcocoa_ref window;
    libcocoa_ref scroll;
    libcocoa_ref editor;
    libcocoa_ref file;
    libcocoa_ref feedback;
    libcocoa_ref saved_text;
} Example;

static void mark_saved(Example *example)
{
    libcocoa_ref snapshot = libcocoa_text_editor_copy_text(example->editor);
    if (snapshot) {
        libcocoa_release(example->saved_text);
        example->saved_text = snapshot;
        libcocoa_window_set_document_edited(example->window, false);
    }
}

static void update_edited(void *context)
{
    Example *example = context;
    libcocoa_ref text = libcocoa_text_editor_copy_text(example->editor);
    libcocoa_window_set_document_edited(example->window, !libcocoa_string_equal(text, example->saved_text));
    libcocoa_release(text);
    libcocoa_control_text(example->feedback, "");
}

static void reload(void *context)
{
    Example *example = context;
    bool loaded = libcocoa_text_editor_import_utf8_file(example->editor, example->file);
    libcocoa_control_text(example->feedback, loaded ? "" : "Could not read a UTF-8 text file");
    if (loaded) {
        mark_saved(example);
        libcocoa_text_editor_select(example->editor, (libcocoa_text_range){0, 0});
    }
}

static void save(void *context)
{
    Example *example = context;
    bool saved = libcocoa_text_editor_save_utf8_file(example->editor, example->file);
    if (saved) {
        mark_saved(example);
    }
    libcocoa_control_text(example->feedback, saved ? "Saved" : "Could not save the file");
}

static void start(void *context)
{
    Example *example = context;
    libcocoa_ref path = libcocoa_string_from_utf8(example->path);
    example->file = path ? libcocoa_retain(libcocoa_url_from_path(path)) : NULL;
    example->window = libcocoa_window_create(LIBCOCOA_WINDOW_STANDARD, 500, 300, "Text File");
    example->scroll = libcocoa_text_editor_create(&example->editor);
    example->feedback = libcocoa_control_label("");
    libcocoa_ref button = libcocoa_control_button("Reload", reload, example);
    libcocoa_ref save_button = libcocoa_control_button("Save", save, example);
    if (!example->file || !example->window || !example->scroll || !example->feedback || !button || !save_button) {
        fputs("Could not create the text file window.\n", stderr);
        exit(EXIT_FAILURE);
    }
    mark_saved(example);
    if (!libcocoa_text_editor_set_change_callback(example->editor, update_edited, example)) {
        fputs("Could not monitor text changes.\n", stderr);
        exit(EXIT_FAILURE);
    }
    const libcocoa_ref controls[] = {button, save_button, example->feedback};
    libcocoa_ref toolbar = libcocoa_stack_create(false, 8, controls, 3);
    libcocoa_window_layout(example->window, toolbar, example->scroll, 12, 8);
    libcocoa_release(toolbar);
    libcocoa_release(button);
    libcocoa_release(save_button);
    libcocoa_window_set_represented_file(example->window, example->file);
    libcocoa_window_minimum(example->window, 350, 150);
    libcocoa_window_center(example->window);
    libcocoa_window_focus(example->window);
    libcocoa_window_focus_view(example->window, example->editor);
    reload(example);
}

static void shutdown(void *context)
{
    Example *example = context;
    libcocoa_text_editor_set_change_callback(example->editor, NULL, NULL);
    libcocoa_release(example->window);
    libcocoa_release(example->scroll);
    libcocoa_release(example->feedback);
    libcocoa_release(example->file);
    libcocoa_release(example->saved_text);
}

int main(int argc, char **argv)
{
    if (argc != 2 || !argv[1][0]) {
        fputs("Usage: text_file PATH\n", stderr);
        return EXIT_FAILURE;
    }
    Example example = {.path = argv[1]};
    const libcocoa_application_callbacks callbacks = {
        .quit_title = "Quit Text File", .quit_after_last_window = true,
        .start = start, .shutdown = shutdown, .context = &example,
    };
    libcocoa_application_run(&callbacks);
    return EXIT_SUCCESS;
}
