#include <libcocoa/date_picker.h>
#include <libcocoa/libcocoa.h>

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
    CHECK(!libcocoa_date_picker_create(INFINITY));
    CHECK(isnan(libcocoa_date_picker_date(NULL)));
    libcocoa_ref picker = libcocoa_date_picker_create(-86400.5);
    CHECK(picker && libcocoa_date_picker_date(picker) == -86400.5);
    CHECK(libcocoa_date_picker_set_date(picker, 3600.25));
    CHECK(!libcocoa_date_picker_set_date(picker, NAN));
    CHECK(libcocoa_date_picker_date(picker) == 3600.25);
    CHECK(libcocoa_date_picker_set_date(picker, 0));
    CHECK(libcocoa_date_picker_date(picker) == 0);
    libcocoa_release(picker);
    libcocoa_pool_drain(pool);
    return EXIT_SUCCESS;
}
