#include <libcocoa/libcocoa.h>
#include <libcocoa/windows.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define CHECK(condition) do { \
    if (!(condition)) { \
        fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #condition); \
        return EXIT_FAILURE; \
    } \
} while (0)

static const char *autosave_name(libcocoa_ref window)
{
    id value = ((id (*)(id, SEL))objc_msgSend)((id)window, ObjC_selRegisterName("frameAutosaveName"));
    return NSString_UTF8String(value);
}

int main(void)
{
    libcocoa_ref pool = libcocoa_pool_create();
    CHECK(NSApplication_sharedApplication());
    libcocoa_ref first = libcocoa_window_create(LIBCOCOA_WINDOW_STANDARD, 240, 120, "First");
    libcocoa_ref second = libcocoa_window_create(LIBCOCOA_WINDOW_STANDARD, 240, 120, "Second");
    CHECK(first && second);
    CHECK(!libcocoa_window_zoomed(NULL));
    CHECK(!libcocoa_window_set_zoomed(NULL, true));
    CHECK(!libcocoa_window_set_zoomed(first, true));
    libcocoa_ref fixed = libcocoa_window_create(LIBCOCOA_WINDOW_BORDERLESS_PALETTE, 240, 120, "Fixed");
    CHECK(fixed);
    libcocoa_window_focus(fixed);
    CHECK(!libcocoa_window_set_zoomed(fixed, true));
    libcocoa_window_close(fixed);
    libcocoa_release(fixed);
    char name[64];
    snprintf(name, sizeof(name), "libcocoa-frame-test-%ld", (long)getpid());
    CHECK(!libcocoa_window_set_frame_autosave_name(NULL, name));
    CHECK(libcocoa_window_set_frame_autosave_name(first, name));
    CHECK(!libcocoa_window_set_frame_autosave_name(first, "\xff"));
    const char *actual = autosave_name(first);
    CHECK(actual && strcmp(actual, name) == 0);
    CHECK(!libcocoa_window_set_frame_autosave_name(second, name));
    CHECK(libcocoa_window_set_frame_autosave_name(first, NULL));
    CHECK(libcocoa_window_set_frame_autosave_name(second, name));
    CHECK(libcocoa_window_set_frame_autosave_name(second, ""));
    libcocoa_release(second);
    libcocoa_release(first);
    libcocoa_pool_drain(pool);
    return EXIT_SUCCESS;
}
