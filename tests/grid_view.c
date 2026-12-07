#include <libcocoa/common/types.h>
#include <libcocoa/grid_view.h>
#include <libcocoa/interface.h>
#include <libcocoa/views.h>
#include <libcocoa/windows.h>

#include <math.h>
#include <stdint.h>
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
    CHECK(libcocoa_application_initialize());
    libcocoa_ref label = libcocoa_control_label("Name");
    libcocoa_ref field = libcocoa_control_entry("Your name", 160);
    const libcocoa_ref cells[] = {label, field};
    const libcocoa_ref duplicate[] = {label, label};
    CHECK(!libcocoa_grid_create(0, 1, cells, 0, 0));
    CHECK(!libcocoa_grid_create(SIZE_MAX, 2, cells, 0, 0));
    CHECK(!libcocoa_grid_create(1, 2, cells, NAN, 0));
    CHECK(!libcocoa_grid_create(1, 2, duplicate, 0, 0));
    CHECK(!libcocoa_view_parent(label));
    libcocoa_view_attach(field, label);
    CHECK(!libcocoa_grid_create(1, 2, cells, 0, 0));
    CHECK(libcocoa_view_parent(field) == label && !libcocoa_view_parent(label));
    libcocoa_view_detach(field);
    libcocoa_ref grid = libcocoa_grid_create(1, 2, cells, 5, 10);
    CHECK(grid);
    libcocoa_release(field);
    libcocoa_release(label);
    id cell = ((id (*)(id, SEL, NSInteger, NSInteger))objc_msgSend)(
        (id)grid, sel_registerName("cellAtColumnIndex:rowIndex:"), 1, 0);
    CHECK(((id (*)(id, SEL))objc_msgSend)(cell, sel_registerName("contentView")) == (id)field);
    libcocoa_release(grid);
    libcocoa_pool_drain(pool);
    return EXIT_SUCCESS;
}
