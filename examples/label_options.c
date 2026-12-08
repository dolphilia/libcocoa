#include <libcocoa/interface.h>
#include <libcocoa/segmented_control.h>
#include <libcocoa/views.h>
#include <libcocoa/windows.h>

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    libcocoa_ref window;
    libcocoa_ref label;
    libcocoa_ref explanation;
    libcocoa_ref selectable;
    libcocoa_ref accent;
    libcocoa_ref compact;
    libcocoa_ref truncation;
} Example;

static void set_selectable(void *context)
{
    Example *example = context;
    libcocoa_label_set_selectable(example->label, libcocoa_checkbox_checked(example->selectable));
}

static void set_compact(void *context)
{
    Example *example = context;
    libcocoa_label_set_line_limit(example->explanation, libcocoa_checkbox_checked(example->compact) ? 1 : 0);
}

static void set_accent(void *context)
{
    Example *example = context;
    const libcocoa_rgba accent = {0.18, 0.52, 0.74, 1};
    libcocoa_label_set_text_color(example->label, libcocoa_checkbox_checked(example->accent) ? &accent : NULL);
}

static void set_truncation(void *context)
{
    Example *example = context;
    const libcocoa_label_truncation positions[] = {
        LIBCOCOA_LABEL_TRUNCATE_HEAD, LIBCOCOA_LABEL_TRUNCATE_MIDDLE, LIBCOCOA_LABEL_TRUNCATE_TAIL,
    };
    long selected = libcocoa_segmented_control_selection(example->truncation);
    if (selected >= 0 && (size_t)selected < sizeof(positions) / sizeof(positions[0])) {
        libcocoa_label_set_truncation(example->label, positions[selected]);
    }
}

static void start(void *context)
{
    Example *example = context;
    example->window = libcocoa_window_create(LIBCOCOA_WINDOW_STANDARD, 525, 210, "Label Options");
    example->label = libcocoa_control_label(
        "Reference: AX-4812 · Regional support requested a replacement part and is waiting for shipping confirmation · Order: WS-90352");
    example->explanation = libcocoa_control_wrapping_label(
        "Keep this reference number so support can look up the details of your request after the window closes.");
    example->compact = libcocoa_control_checkbox("Limit to One Line", false, set_compact, example);
    example->accent = libcocoa_control_checkbox("Highlight Reference", false, set_accent, example);
    example->selectable = libcocoa_control_checkbox("Selectable Reference", false, set_selectable, example);
    const char *positions[] = {"Omit Start", "Omit Middle", "Omit End"};
    example->truncation = libcocoa_segmented_control_create(positions, sizeof(positions) / sizeof(positions[0]));
    libcocoa_ref preview = libcocoa_view_create(0, 0, 0, 0);
    if (!example->explanation || !example->compact || !example->accent || !example->window || !example->label ||
        !example->selectable || !preview || !libcocoa_segmented_control_select(example->truncation, 2) ||
        !libcocoa_segmented_control_set_callback(example->truncation, set_truncation, example)) {
        fputs("Could not create the label window.\n", stderr);
        exit(EXIT_FAILURE);
    }
    const libcocoa_ref controls[] = {example->accent, example->compact, example->selectable};
    libcocoa_ref options = libcocoa_stack_create(false, 8, controls, sizeof(controls) / sizeof(controls[0]));
    const libcocoa_ref header_items[] = {options, example->truncation};
    libcocoa_ref header = libcocoa_stack_create(true, 8, header_items, 2);
    libcocoa_view_attach_fill(example->label, preview);
    const libcocoa_ref labels[] = {preview, example->explanation};
    libcocoa_ref body = libcocoa_stack_create(true, 8, labels, 2);
    libcocoa_stack_fill_equally(body, 0);
    libcocoa_window_layout(example->window, header, body, 12, 8);
    libcocoa_release(preview);
    libcocoa_release(body);
    libcocoa_release(header);
    libcocoa_release(options);
    libcocoa_window_center(example->window);
    libcocoa_window_focus(example->window);
}

static void shutdown(void *context)
{
    Example *example = context;
    libcocoa_segmented_control_set_callback(example->truncation, NULL, NULL);
    libcocoa_release(example->window);
    libcocoa_release(example->label);
    libcocoa_release(example->explanation);
    libcocoa_release(example->selectable);
    libcocoa_release(example->accent);
    libcocoa_release(example->compact);
    libcocoa_release(example->truncation);
}

int main(void)
{
    Example example = {0};
    const libcocoa_application_callbacks callbacks = {
        .quit_title = "Quit Label Options", .quit_after_last_window = true,
        .start = start, .shutdown = shutdown, .context = &example,
    };
    libcocoa_application_run(&callbacks);
    return EXIT_SUCCESS;
}
