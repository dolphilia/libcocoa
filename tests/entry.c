#include <libcocoa/entry.h>
#include <libcocoa/interface.h>
#include <libcocoa/secure_entry.h>
#include <libcocoa/windows.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
    libcocoa_ref field = libcocoa_control_entry("Email", 150);
    libcocoa_ref secure = libcocoa_secure_entry_create("Password", 150);
    CHECK(field && secure && !libcocoa_entry_copy_text(NULL) && !libcocoa_entry_copy_text(secure));
    libcocoa_release(secure);
    CHECK(!libcocoa_entry_set_text(NULL, "Text"));
    CHECK(libcocoa_entry_set_text(field, "日本語 🍐"));
    CHECK(!libcocoa_entry_set_text(field, "\xff"));
    CHECK(!libcocoa_entry_set_text(field, NULL));
    libcocoa_ref snapshot = libcocoa_entry_copy_text(field);
    CHECK(snapshot);
    CHECK(libcocoa_entry_set_text(field, ""));
    libcocoa_ref empty = libcocoa_entry_copy_text(field);
    CHECK(empty && strcmp(libcocoa_string_utf8(empty), "") == 0);
    libcocoa_release(empty);
    libcocoa_release(field);
    CHECK(strcmp(libcocoa_string_utf8(snapshot), "日本語 🍐") == 0);
    libcocoa_release(snapshot);
    libcocoa_pool_drain(pool);
    return EXIT_SUCCESS;
}
