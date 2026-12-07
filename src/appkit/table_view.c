#include "libcocoa/table_view.h"
#include "libcocoa/appkit/control.h"
#include "libcocoa/appkit/text_field.h"
#include "libcocoa/common/objc_utils.h"

#include <limits.h>

static char rowsKey;
static char delegateKey;

static id objectProperty(id object, const char *selector) {
    return ((id (*)(id, SEL))objc_msgSend)(object, sel_registerName(selector));
}

static void setObjectProperty(id object, const char *selector, id value) {
    ((void (*)(id, SEL, id))objc_msgSend)(object, sel_registerName(selector), value);
}

static void setBoolProperty(id object, const char *selector, BOOL value) {
    ((void (*)(id, SEL, BOOL))objc_msgSend)(object, sel_registerName(selector), value);
}

static NSInteger numberOfRows(id self, SEL command, id table) {
    (void)self;
    (void)command;
    return CFArrayGetCount((CFArrayRef)objc_getAssociatedObject(table, &rowsKey));
}

static id viewForRow(id self, SEL command, id table, id column, NSInteger row) {
    (void)command;
    CFArrayRef rows = (CFArrayRef)objc_getAssociatedObject(table, &rowsKey);
    if (column == nil || row < 0 || row >= CFArrayGetCount(rows)) {
        return nil;
    }

    id text = (id)CFArrayGetValueAtIndex(rows, row);
    id identifier = objectProperty(column, "identifier");
    id cell = ((id (*)(id, SEL, id, id))objc_msgSend)(table,
        sel_registerName("makeViewWithIdentifier:owner:"), identifier, self);
    if (cell == nil) {
        cell = NSTextField_labelWithString(text);
        setObjectProperty(cell, "setIdentifier:", identifier);
    } else {
        NSControl_setStringValue(cell, text);
    }
    return cell;
}

static Class tableDelegateClass(void) {
    static Class cls;
    if (cls != Nil) {
        return cls;
    }
    Class candidate = objc_allocateClassPair(objc_getClass("NSObject"), "LibcocoaTableDelegate", 0);
    if (candidate == Nil) {
        return Nil;
    }
    if (!class_addMethod(candidate, sel_registerName("numberOfRowsInTableView:"), (IMP)numberOfRows, "q@:@") ||
        !class_addMethod(candidate, sel_registerName("tableView:viewForTableColumn:row:"), (IMP)viewForRow, "@@:@@q")) {
        objc_disposeClassPair(candidate);
        return Nil;
    }
    objc_registerClassPair(candidate);
    cls = candidate;
    return cls;
}

static id createView(const char *className, CGRect frame) {
    id view = objectProperty((id)objc_getClass(className), "alloc");
    return ((id (*)(id, SEL, CGRect))objc_msgSend)(view, sel_registerName("initWithFrame:"), frame);
}

static CFArrayRef copyRows(const char *const *rows, size_t count) {
    if ((rows == NULL && count != 0) || count > LONG_MAX) {
        return NULL;
    }
    CFMutableArrayRef values = CFArrayCreateMutable(NULL, 0, &kCFTypeArrayCallBacks);
    if (values == NULL) {
        return NULL;
    }
    for (size_t i = 0; i < count; ++i) {
        CFStringRef value = rows[i] == NULL ? NULL : CFStringCreateWithCString(NULL, rows[i], kCFStringEncodingUTF8);
        if (value == NULL) {
            CFRelease(values);
            return NULL;
        }
        CFArrayAppendValue(values, value);
        CFRelease(value);
    }
    return values;
}

static void setRows(id table, CFArrayRef values) {
    objc_setAssociatedObject(table, &rowsKey, (id)values, OBJC_ASSOCIATION_RETAIN_NONATOMIC);
}

libcocoa_ref libcocoa_table_create(const char *const *rows, size_t count) {
    if (class_getClassMethod(objc_getClass("NSTextField"), sel_registerName("labelWithString:")) == NULL) {
        return NULL;
    }
    Class cls = tableDelegateClass();
    if (cls == Nil) {
        return NULL;
    }
    CFArrayRef values = copyRows(rows, count);
    if (!values) {
        return NULL;
    }

    CGRect frame = CGRectMake(0, 0, 200, 120);
    id scroll = createView("NSScrollView", frame);
    id table = createView("NSTableView", frame);
    id delegate = objectProperty((id)cls, "new");
    id identifier = (id)CFSTR("Text");
    id column = objectProperty((id)objc_getClass("NSTableColumn"), "alloc");
    column = ((id (*)(id, SEL, id))objc_msgSend)(column, sel_registerName("initWithIdentifier:"), identifier);
    if (scroll == nil || table == nil || delegate == nil || column == nil) {
        ObjC_release(scroll);
        ObjC_release(table);
        ObjC_release(delegate);
        ObjC_release(column);
        CFRelease(values);
        return NULL;
    }

    setRows(table, values);
    CFRelease(values);
    objc_setAssociatedObject(table, &delegateKey, delegate, OBJC_ASSOCIATION_RETAIN_NONATOMIC);

    setObjectProperty(table, "addTableColumn:", column);
    setObjectProperty(table, "setHeaderView:", nil);
    setBoolProperty(table, "setAllowsEmptySelection:", YES);
    setBoolProperty(table, "setAllowsMultipleSelection:", NO);
    const NSUInteger widthSizable = 1 << 1; /* NSViewWidthSizable */
    ((void (*)(id, SEL, NSUInteger))objc_msgSend)(table, sel_registerName("setAutoresizingMask:"), widthSizable);
    setObjectProperty(table, "setDelegate:", delegate);
    setObjectProperty(table, "setDataSource:", delegate);

    setBoolProperty(scroll, "setHasVerticalScroller:", YES);
    setObjectProperty(scroll, "setDocumentView:", table);
    ((void (*)(id, SEL))objc_msgSend)(table, sel_registerName("reloadData"));
    ObjC_release(column);
    ObjC_release(delegate);
    ObjC_release(table);
    return (libcocoa_ref)scroll;
}

bool libcocoa_table_replace_rows(libcocoa_ref table, const char *const *rows, size_t count) {
    if (!table) {
        return false;
    }
    CFArrayRef values = copyRows(rows, count);
    if (!values) {
        return false;
    }
    id document = objectProperty((id)table, "documentView");
    setObjectProperty(document, "deselectAll:", nil);
    setRows(document, values);
    CFRelease(values);
    ((void (*)(id, SEL))objc_msgSend)(document, sel_registerName("reloadData"));
    return true;
}

ptrdiff_t libcocoa_table_selected_row(libcocoa_ref table) {
    if (table == NULL) {
        return -1;
    }
    return ((NSInteger (*)(id, SEL))objc_msgSend)(objectProperty((id)table, "documentView"),
        sel_registerName("selectedRow"));
}

bool libcocoa_table_select_row(libcocoa_ref table, ptrdiff_t row) {
    if (table == NULL || row < -1) {
        return false;
    }
    id document = objectProperty((id)table, "documentView");
    NSInteger count = ((NSInteger (*)(id, SEL))objc_msgSend)(document, sel_registerName("numberOfRows"));
    if (row >= count) {
        return false;
    }
    if (row == -1) {
        setObjectProperty(document, "deselectAll:", nil);
    } else {
        id indexes = ((id (*)(id, SEL, NSUInteger))objc_msgSend)((id)objc_getClass("NSIndexSet"),
            sel_registerName("indexSetWithIndex:"), (NSUInteger)row);
        ((void (*)(id, SEL, id, BOOL))objc_msgSend)(document, sel_registerName("selectRowIndexes:byExtendingSelection:"),
            indexes, NO);
    }
    return true;
}
