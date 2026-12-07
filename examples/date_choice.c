#include <libcocoa/date_picker.h>
#include <libcocoa/interface.h>
#include <libcocoa/windows.h>

#include <CoreFoundation/CoreFoundation.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    libcocoa_ref window;
    libcocoa_ref picker;
    libcocoa_ref label;
} Example;

static void read_date(void *context)
{
    Example *example = context;
    double seconds = libcocoa_date_picker_date(example->picker) + kCFAbsoluteTimeIntervalSince1970;
    char text[80];
    struct tm utc;
    if (isfinite(seconds) && fabs(seconds) < (double)INT64_MAX) {
        time_t timestamp = (time_t)floor(seconds);
        if (gmtime_r(&timestamp, &utc) &&
            strftime(text, sizeof(text), "%Y-%m-%d %H:%M:%S UTC", &utc)) {
            libcocoa_control_text(example->label, text);
            return;
        }
    }
    libcocoa_control_text(example->label, "Date unavailable");
}

static void start(void *context)
{
    Example *example = context;
    example->window = libcocoa_window_create(LIBCOCOA_WINDOW_STANDARD, 400, 130, "Date and Time");
    double now = floor(CFAbsoluteTimeGetCurrent());
    example->picker = libcocoa_date_picker_create(now);
    example->label = libcocoa_control_label("");
    libcocoa_ref button = libcocoa_control_button("Read UTC", read_date, example);
    if (!example->window || !example->label || !example->picker || !button ||
        !libcocoa_date_picker_set_limits(example->picker, now, now + 7 * 86400)) {
        fputs("Could not create the date and time controls.\n", stderr);
        exit(EXIT_FAILURE);
    }
    read_date(example);
    libcocoa_ref range = libcocoa_control_label("Choose a time within the next seven days");
    const libcocoa_ref inputs[] = {example->picker, button};
    libcocoa_ref row = libcocoa_stack_create(false, 8, inputs, 2);
    const libcocoa_ref header_items[] = {range, row};
    libcocoa_ref header = libcocoa_stack_create(true, 8, header_items, 2);
    libcocoa_window_layout(example->window, header, example->label, 12, 8);
    libcocoa_release(header);
    libcocoa_release(range);
    libcocoa_release(row);
    libcocoa_release(button);
    libcocoa_window_minimum(example->window, 330, 110);
    libcocoa_window_center(example->window);
    libcocoa_window_focus(example->window);
}

static void shutdown(void *context)
{
    Example *example = context;
    libcocoa_release(example->window);
    libcocoa_release(example->picker);
    libcocoa_release(example->label);
}

int main(void)
{
    Example example = {0};
    const libcocoa_application_callbacks callbacks = {
        .quit_title = "Quit Date and Time", .quit_after_last_window = true,
        .start = start, .shutdown = shutdown, .context = &example,
    };
    libcocoa_application_run(&callbacks);
    return EXIT_SUCCESS;
}
