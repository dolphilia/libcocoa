#include <libcocoa/libcocoa.h>
#include <libcocoa/scroll_view.h>
#include <libcocoa/views.h>

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define CHECK(condition) do { \
    if (!(condition)) { \
        fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #condition); \
        return EXIT_FAILURE; \
    } \
} while (0)

static CGRect visible_rect(libcocoa_ref scroll)
{
    SEL selector = ObjC_selRegisterName("documentVisibleRect");
#if defined(__x86_64__)
    return ((CGRect (*)(id, SEL))objc_msgSend_stret)((id)scroll, selector);
#else
    return ((CGRect (*)(id, SEL))objc_msgSend)((id)scroll, selector);
#endif
}

int main(void)
{
    libcocoa_ref pool = libcocoa_pool_create();
    CHECK(NSApplication_sharedApplication());
    libcocoa_ref document = libcocoa_view_create(0, 0, 800, 800);
    CHECK(document && !libcocoa_scroll_view_create(NULL, true, true));
    libcocoa_ref scroll = libcocoa_scroll_view_create(document, true, true);
    CHECK(scroll && !libcocoa_scroll_view_create(document, true, true));
    libcocoa_release(document);

    CGRect first = CGRectMake(10, 10, 20, 20);
    CGRect last = CGRectMake(700, 700, 40, 40);
    libcocoa_scroll_view_reveal(scroll, 10, 10, 20, 20);
    CHECK(CGRectContainsRect(visible_rect(scroll), first));
    CHECK(libcocoa_scroll_view_reveal(scroll, 700, 700, 40, 40));
    CHECK(CGRectContainsRect(visible_rect(scroll), last));
    CHECK(!libcocoa_scroll_view_reveal(scroll, 700, 700, 40, 40));
    CHECK(!libcocoa_scroll_view_reveal(scroll, NAN, 20, 20, 20));
    CHECK(!libcocoa_scroll_view_reveal(scroll, 20, 20, 20, -1));
    CHECK(CGRectContainsRect(visible_rect(scroll), last));
    CHECK(libcocoa_scroll_view_reveal(scroll, 10, 10, 20, 20));
    CHECK(CGRectContainsRect(visible_rect(scroll), first));
    libcocoa_release(scroll);
    libcocoa_pool_drain(pool);
    return EXIT_SUCCESS;
}
