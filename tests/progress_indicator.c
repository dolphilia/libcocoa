#include <libcocoa/libcocoa.h>
#include <libcocoa/progress_indicator.h>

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
    libcocoa_ref progress = libcocoa_progress_indicator_create();
    CHECK(progress && libcocoa_progress_indicator_fraction(progress) == 0);
    CHECK(isnan(libcocoa_progress_indicator_fraction(NULL)));
    CHECK(!libcocoa_progress_indicator_set_fraction(NULL, 0));
    CHECK(libcocoa_progress_indicator_set_fraction(progress, 0.375));
    CHECK(!libcocoa_progress_indicator_set_fraction(progress, -0.1));
    CHECK(!libcocoa_progress_indicator_set_fraction(progress, 1.1));
    CHECK(!libcocoa_progress_indicator_set_fraction(progress, NAN));
    CHECK(!libcocoa_progress_indicator_set_fraction(progress, INFINITY));
    CHECK(libcocoa_progress_indicator_fraction(progress) == 0.375);
    CHECK(libcocoa_progress_indicator_set_fraction(progress, 1));
    CHECK(libcocoa_progress_indicator_fraction(progress) == 1);
    CHECK(libcocoa_progress_indicator_set_fraction(progress, 0));
    CHECK(libcocoa_progress_indicator_fraction(progress) == 0);
    libcocoa_release(progress);
    libcocoa_pool_drain(pool);
    return EXIT_SUCCESS;
}
