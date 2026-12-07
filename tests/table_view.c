#include <libcocoa/libcocoa.h>
#include <libcocoa/table_view.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHECK(condition) do { \
    if (!(condition)) { \
        fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #condition); \
        return EXIT_FAILURE; \
    } \
} while (0)

int main(void) {
    id pool = NSAutoreleasePool_new();
    CHECK(NSApplication_sharedApplication() != nil);
    CHECK(libcocoa_table_create(NULL, 1) == NULL);
    const char *const invalid[] = {"valid", "\xff"};
    CHECK(libcocoa_table_create(invalid, 2) == NULL);
    libcocoa_ref empty = libcocoa_table_create(NULL, 0);
    CHECK(empty != NULL);
    CHECK(libcocoa_table_selected_row(empty) == -1);
    CHECK(!libcocoa_table_select_row(empty, 0));
    libcocoa_release(empty);

    char first[] = "かな 🍐";
    const char *const rows[] = {first, "", "last"};
    id creationPool = NSAutoreleasePool_new();
    libcocoa_ref table = libcocoa_table_create(rows, 3);
    CHECK(table != NULL);
    NSAutoreleasePool_drain(creationPool);
    memset(first, 'x', sizeof(first) - 1);

    id document = ((id (*)(id, SEL))objc_msgSend)((id)table, ObjC_selRegisterName("documentView"));
    SEL viewAt = ObjC_selRegisterName("viewAtColumn:row:makeIfNecessary:");
    id view = ((id (*)(id, SEL, NSInteger, NSInteger, BOOL))objc_msgSend)(document, viewAt, 0, 0, YES);
    const char *value = NSString_UTF8String(NSControl_stringValue(view));
    CHECK(value != NULL && strcmp(value, "かな 🍐") == 0);
    view = ((id (*)(id, SEL, NSInteger, NSInteger, BOOL))objc_msgSend)(document, viewAt, 0, 1, YES);
    value = NSString_UTF8String(NSControl_stringValue(view));
    CHECK(value != NULL && strcmp(value, "") == 0);

    CHECK(libcocoa_table_selected_row(table) == -1);
    CHECK(libcocoa_table_select_row(table, 0));
    CHECK(libcocoa_table_selected_row(table) == 0);
    CHECK(libcocoa_table_select_row(table, 2));
    CHECK(!libcocoa_table_select_row(table, 3));
    CHECK(!libcocoa_table_select_row(table, -2));
    CHECK(libcocoa_table_selected_row(table) == 2);
    CHECK(!libcocoa_table_replace_rows(NULL, rows, 3));
    CHECK(!libcocoa_table_replace_rows(table, invalid, 2));
    CHECK(libcocoa_table_selected_row(table) == 2);
    char changed[] = "新しい行";
    const char *const next[] = {changed};
    CHECK(libcocoa_table_replace_rows(table, next, 1));
    memset(changed, 'x', sizeof(changed) - 1);
    CHECK(libcocoa_table_selected_row(table) == -1);
    CHECK(!libcocoa_table_select_row(table, 1));
    view = ((id (*)(id, SEL, NSInteger, NSInteger, BOOL))objc_msgSend)(document, viewAt, 0, 0, YES);
    value = NSString_UTF8String(NSControl_stringValue(view));
    CHECK(value && strcmp(value, "新しい行") == 0);
    CHECK(libcocoa_table_select_row(table, 0));
    CHECK(libcocoa_table_select_row(table, -1));
    CHECK(libcocoa_table_replace_rows(table, NULL, 0));
    CHECK(libcocoa_table_selected_row(table) == -1);
    CHECK(!libcocoa_table_select_row(table, 0));
    libcocoa_release(table);
    NSAutoreleasePool_drain(pool);
    return EXIT_SUCCESS;
}
