#include <libcocoa/interface.h>
#include <libcocoa/segmented_control.h>
#include <libcocoa/windows.h>

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    libcocoa_ref window;
    libcocoa_ref choices;
    libcocoa_ref shadow;
    libcocoa_ref tint;
    libcocoa_ref hide_title;
} Example;

static void change(void *context)
{
    Example *example = context;
    const libcocoa_window_appearance modes[] = {
        LIBCOCOA_APPEARANCE_SYSTEM, LIBCOCOA_APPEARANCE_LIGHT, LIBCOCOA_APPEARANCE_DARK,
    };
    long index = libcocoa_segmented_control_selection(example->choices);
    const char *const titles[] = {"Window Appearance", "Window Appearance — Light", "Window Appearance — Dark"};
    if (index < 0 || (size_t)index >= sizeof(modes) / sizeof(modes[0])) return;
    if (libcocoa_window_set_appearance(example->window, modes[index])) {
        libcocoa_window_set_title(example->window, titles[index]);
    } else {
        fputs("The selected appearance is unavailable.\n", stderr);
    }
}

static void change_shadow(void *context)
{
    Example *example = context;
    libcocoa_window_set_shadow(example->window, libcocoa_checkbox_checked(example->shadow));
}

static void change_tint(void *context)
{
    Example *example = context;
    libcocoa_rgba color = {0.34, 0.60, 0.65, 1};
    libcocoa_window_set_background_color(example->window,
        libcocoa_checkbox_checked(example->tint) ? &color : NULL);
}

static void change_title_visibility(void *context)
{
    Example *example = context;
    libcocoa_window_set_title_visible(example->window, !libcocoa_checkbox_checked(example->hide_title));
}

static void start(void *context)
{
    Example *example = context;
    const char *labels[] = {"System", "Light", "Dark"};
    example->window = libcocoa_window_create(LIBCOCOA_WINDOW_STANDARD, 300, 157, "Window Appearance");
    example->choices = libcocoa_segmented_control_create(labels, 3);
    example->shadow = libcocoa_control_checkbox("Window Shadow", true, change_shadow, example);
    example->tint = libcocoa_control_checkbox("Tint Background", false, change_tint, example);
    example->hide_title = libcocoa_control_checkbox("Hide Title", false, change_title_visibility, example);
    const libcocoa_ref controls[] = {example->choices, example->shadow, example->tint, example->hide_title};
    libcocoa_ref header = libcocoa_stack_create(true, 8, controls, 4);
    if (!example->window || !example->shadow || !example->tint || !example->hide_title || !header ||
        !libcocoa_segmented_control_set_callback(example->choices, change, example)) {
        fputs("Could not create the appearance window.\n", stderr);
        exit(EXIT_FAILURE);
    }
    libcocoa_window_layout(example->window, header, NULL, 16, 8);
    libcocoa_release(header);
    libcocoa_window_minimum(example->window, 230, 132);
    libcocoa_window_center(example->window);
    libcocoa_window_focus(example->window);
}

static void shutdown(void *context)
{
    Example *example = context;
    libcocoa_segmented_control_set_callback(example->choices, NULL, NULL);
    libcocoa_release(example->window);
    libcocoa_release(example->choices);
    libcocoa_release(example->shadow);
    libcocoa_release(example->tint);
    libcocoa_release(example->hide_title);
}

int main(void)
{
    Example example = {0};
    const libcocoa_application_callbacks callbacks = {
        .quit_title = "Quit Window Appearance", .quit_after_last_window = true,
        .start = start, .shutdown = shutdown, .context = &example,
    };
    libcocoa_application_run(&callbacks);
    return EXIT_SUCCESS;
}
