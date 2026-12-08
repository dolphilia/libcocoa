#include "libcocoa/grid_view.h"
#include "libcocoa/common/types.h"

#include <math.h>

static id grid_row(libcocoa_ref grid, size_t row)
{
    if (!((BOOL (*)(id, SEL, Class))objc_msgSend)(
        (id)grid, sel_registerName("isKindOfClass:"), objc_getClass("NSGridView"))) {
        return nil;
    }
    NSInteger count = ((NSInteger (*)(id, SEL))objc_msgSend)((id)grid, sel_registerName("numberOfRows"));
    if (row >= (size_t)count) {
        return nil;
    }
    return ((id (*)(id, SEL, NSInteger))objc_msgSend)((id)grid, sel_registerName("rowAtIndex:"), (NSInteger)row);
}

bool libcocoa_grid_row_set_padding(libcocoa_ref grid, size_t row, double top, double bottom)
{
    if (!isfinite(top) || !isfinite(bottom) || top < 0 || bottom < 0) {
        return false;
    }
    id item = grid_row(grid, row);
    if (!item) {
        return false;
    }
    void (*set_padding)(id, SEL, CGFloat) = (void (*)(id, SEL, CGFloat))objc_msgSend;
    set_padding(item, sel_registerName("setTopPadding:"), top);
    set_padding(item, sel_registerName("setBottomPadding:"), bottom);
    return true;
}

bool libcocoa_grid_row_set_hidden(libcocoa_ref grid, size_t row, bool hidden)
{
    id item = grid_row(grid, row);
    if (!item) {
        return false;
    }
    ((void (*)(id, SEL, BOOL))objc_msgSend)(item, sel_registerName("setHidden:"), hidden);
    return true;
}
