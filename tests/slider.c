#include <libcocoa/libcocoa.h>
#include <libcocoa/slider.h>

#include <float.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define CHECK(condition) do { \
    if (!(condition)) { \
        fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #condition); \
        return EXIT_FAILURE; \
    } \
} while (0)

int main(void)
{
    libcocoa_ref pool = libcocoa_pool_create();
    CHECK(NSApplication_sharedApplication());
    CHECK(!libcocoa_slider_create(1, 1, 1));
    CHECK(!libcocoa_slider_create(2, 1, 1));
    CHECK(!libcocoa_slider_create(0, 1, -1));
    CHECK(!libcocoa_slider_create(0, INFINITY, 0));
    CHECK(!libcocoa_slider_create(-DBL_MAX, DBL_MAX, 0));
    CHECK(isnan(libcocoa_slider_value(NULL)));
    CHECK(!libcocoa_slider_set_value(NULL, 0));

    libcocoa_ref slider = libcocoa_slider_create(-20, -5, -12.5);
    CHECK(slider);
    CHECK(libcocoa_slider_value(slider) == -12.5);
    CHECK(!libcocoa_slider_set_value(slider, -4));
    CHECK(!libcocoa_slider_set_value(slider, -21));
    CHECK(!libcocoa_slider_set_value(slider, NAN));
    CHECK(libcocoa_slider_value(slider) == -12.5);
    CHECK(libcocoa_slider_set_value(slider, -20));
    CHECK(libcocoa_slider_value(slider) == -20);
    CHECK(libcocoa_slider_set_value(slider, -5));
    CHECK(libcocoa_slider_value(slider) == -5);
    libcocoa_release(slider);
    libcocoa_pool_drain(pool);
    return EXIT_SUCCESS;
}
