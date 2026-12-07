#include <libcocoa/libcocoa.h>
#include <libcocoa/secure_entry.h>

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
    CHECK(!libcocoa_secure_entry_create("Invalid", NAN));
    CHECK(!libcocoa_secure_entry_create("\xff", 100));
    libcocoa_ref field = libcocoa_secure_entry_create("確認", 150);
    CHECK(field);
    libcocoa_ref empty = libcocoa_string_from_utf8("");
    CHECK(libcocoa_string_equal(libcocoa_secure_entry_value(field), empty));
    libcocoa_ref fixture = libcocoa_string_from_utf8("試験入力");
    NSControl_setStringValue((id)field, (id)fixture);
    CHECK(libcocoa_string_equal(libcocoa_secure_entry_value(field), fixture));
    CHECK(libcocoa_secure_entry_clear(field));
    CHECK(libcocoa_string_equal(libcocoa_secure_entry_value(field), empty));
    libcocoa_release(field);
    libcocoa_pool_drain(pool);
    return EXIT_SUCCESS;
}
