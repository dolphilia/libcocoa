#include "libcocoa/tab_view.h"
#include "libcocoa/common/types.h"
#include "libcocoa/views.h"

#include <limits.h>

static id make_items(const libcocoa_tab *tabs, size_t count)
{
    id items = ((id (*)(Class, SEL, NSUInteger))objc_msgSend)(objc_getClass("NSMutableArray"),
        sel_registerName("arrayWithCapacity:"), count);
    CFMutableSetRef views = CFSetCreateMutable(NULL, 0, NULL);
    if (!items || !views) {
        if (views) CFRelease(views);
        return nil;
    }

    Class view_class = objc_getClass("NSView");
    Class item_class = objc_getClass("NSTabViewItem");
    size_t index = 0;
    for (; index < count; ++index) {
        const libcocoa_tab *tab = &tabs[index];
        id view = (id)tab->view;
        if (!tab->title || !((BOOL (*)(id, SEL, Class))objc_msgSend)(
                view, sel_registerName("isKindOfClass:"), view_class) ||
            libcocoa_view_parent(tab->view) || CFSetContainsValue(views, view)) {
            break;
        }
        id title = (id)libcocoa_string_from_utf8(tab->title);
        if (!title) {
            break;
        }
        id item = ((id (*)(Class, SEL))objc_msgSend)(item_class, sel_registerName("alloc"));
        item = ((id (*)(id, SEL, id))objc_msgSend)(item, sel_registerName("initWithIdentifier:"), nil);
        if (!item) {
            break;
        }
        ((void (*)(id, SEL, id))objc_msgSend)(item, sel_registerName("setLabel:"), title);
        ((void (*)(id, SEL, id))objc_msgSend)(items, sel_registerName("addObject:"), item);
        libcocoa_release((libcocoa_ref)item);
        CFSetAddValue(views, view);
    }
    CFRelease(views);
    return index == count ? items : nil;
}

libcocoa_ref libcocoa_tab_view_create(const libcocoa_tab *tabs, size_t count)
{
    if ((!tabs && count) || count > LONG_MAX) {
        return NULL;
    }
    id items = make_items(tabs, count);
    if (!items) {
        return NULL;
    }
    id view = ((id (*)(Class, SEL))objc_msgSend)(objc_getClass("NSTabView"), sel_registerName("alloc"));
    view = ((id (*)(id, SEL, CGRect))objc_msgSend)(view, sel_registerName("initWithFrame:"), CGRectZero);
    if (!view) {
        return NULL;
    }
    for (size_t index = 0; index < count; ++index) {
        id item = (id)libcocoa_array_at((libcocoa_ref)items, index);
        ((void (*)(id, SEL, id))objc_msgSend)(item, sel_registerName("setView:"), (id)tabs[index].view);
        ((void (*)(id, SEL, id))objc_msgSend)(view, sel_registerName("addTabViewItem:"), item);
    }
    if (count) {
        libcocoa_tab_view_select((libcocoa_ref)view, 0);
    }
    return (libcocoa_ref)view;
}

ptrdiff_t libcocoa_tab_view_selected_index(libcocoa_ref tabs)
{
    id item = ((id (*)(id, SEL))objc_msgSend)((id)tabs, sel_registerName("selectedTabViewItem"));
    return item ? ((NSInteger (*)(id, SEL, id))objc_msgSend)(
        (id)tabs, sel_registerName("indexOfTabViewItem:"), item) : -1;
}

bool libcocoa_tab_view_select(libcocoa_ref tabs, size_t index)
{
    NSInteger count = ((NSInteger (*)(id, SEL))objc_msgSend)((id)tabs, sel_registerName("numberOfTabViewItems"));
    if (index >= (size_t)count) {
        return false;
    }
    ((void (*)(id, SEL, NSInteger))objc_msgSend)((id)tabs, sel_registerName("selectTabViewItemAtIndex:"), (NSInteger)index);
    return true;
}
