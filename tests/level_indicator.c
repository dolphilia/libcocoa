#include <libcocoa/libcocoa.h>
#include <libcocoa/level_indicator.h>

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
    CHECK(!libcocoa_capacity_indicator_create(0.9, 0.7));
    CHECK(!libcocoa_capacity_indicator_create(-0.1, 0.7));
    CHECK(!libcocoa_capacity_indicator_create(0.7, INFINITY));
    CHECK(!libcocoa_capacity_indicator_set_fraction(NULL, 1));
    libcocoa_ref indicator = libcocoa_capacity_indicator_create(0.75, 0.9);
    CHECK(indicator);
    double (*value)(id, SEL) = (double (*)(id, SEL))objc_msgSend;
    CHECK(value((id)indicator, sel_registerName("warningValue")) == 0.75);
    CHECK(value((id)indicator, sel_registerName("criticalValue")) == 0.9);
    SEL current = sel_registerName("doubleValue");
    CHECK(value((id)indicator, current) == 0);
    CHECK(libcocoa_capacity_indicator_set_fraction(indicator, 0.8));
    CHECK(!libcocoa_capacity_indicator_set_fraction(indicator, 1.1));
    CHECK(!libcocoa_capacity_indicator_set_fraction(indicator, NAN));
    CHECK(value((id)indicator, current) == 0.8);
    CHECK(!libcocoa_capacity_indicator_set_thresholds(indicator, 0.8, 0.7));
    CHECK(value((id)indicator, sel_registerName("warningValue")) == 0.75);
    CHECK(libcocoa_capacity_indicator_set_thresholds(indicator, 0.95, 1));
    CHECK(libcocoa_capacity_indicator_set_thresholds(indicator, 0.1, 0.3));
    CHECK(value((id)indicator, sel_registerName("warningValue")) == 0.1);
    CHECK(value((id)indicator, sel_registerName("criticalValue")) == 0.3);
    CHECK(value((id)indicator, current) == 0.8);
    SEL ticks = sel_registerName("numberOfTickMarks");
    SEL major_ticks = sel_registerName("numberOfMajorTickMarks");
    NSInteger (*get_count)(id, SEL) = (NSInteger (*)(id, SEL))objc_msgSend;
    CHECK(!libcocoa_capacity_indicator_set_ticks(NULL, 10, 2));
    CHECK(libcocoa_capacity_indicator_set_ticks(indicator, 11, 3));
    CHECK(!libcocoa_capacity_indicator_set_ticks(indicator, 2, 3));
    CHECK(!libcocoa_capacity_indicator_set_ticks(indicator, (size_t)-1, 3));
    CHECK(get_count((id)indicator, ticks) == 11 && get_count((id)indicator, major_ticks) == 3);
    CHECK(value((id)indicator, current) == 0.8);
    CHECK(libcocoa_capacity_indicator_set_ticks(indicator, 0, 0));
    CHECK(get_count((id)indicator, ticks) == 0 && get_count((id)indicator, major_ticks) == 0);
    CHECK(libcocoa_capacity_indicator_set_fraction(indicator, 1));
    CHECK(value((id)indicator, current) == 1);
    libcocoa_release(indicator);
    libcocoa_pool_drain(pool);
    return EXIT_SUCCESS;
}
