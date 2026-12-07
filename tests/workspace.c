#include <libcocoa/workspace.h>

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    libcocoa_ref pool = libcocoa_pool_create();
    libcocoa_ref relative = libcocoa_url_from_string(libcocoa_string_from_utf8("folder/file"));
    bool passed = relative != NULL && !libcocoa_workspace_open_url(NULL) &&
        !libcocoa_workspace_open_url(relative);
    libcocoa_pool_drain(pool);
    if (!passed) {
        fputs("The workspace must reject NULL and relative URLs.\n", stderr);
    }
    return passed ? EXIT_SUCCESS : EXIT_FAILURE;
}
