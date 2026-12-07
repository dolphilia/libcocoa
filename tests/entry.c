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
    libcocoa_control_text(field, "日本語 🍐");
    libcocoa_ref snapshot = libcocoa_entry_copy_text(field);
    CHECK(snapshot);
    libcocoa_control_text(field, "Changed");
    libcocoa_release(field);
    CHECK(strcmp(libcocoa_string_utf8(snapshot), "日本語 🍐") == 0);
    libcocoa_release(snapshot);
    libcocoa_pool_drain(pool);
    return EXIT_SUCCESS;
}
