#include <libcocoa/workspace.h>

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv) {
    if (argc != 2) {
        fputs("Usage: open_location ABSOLUTE_URL\n", stderr);
        return EXIT_FAILURE;
    }

    libcocoa_ref pool = libcocoa_pool_create();
    libcocoa_ref text = libcocoa_string_from_utf8(argv[1]);
    libcocoa_ref url = text == NULL ? NULL : libcocoa_url_from_string(text);
    bool opened = libcocoa_workspace_open_url(url);
    if (!opened) {
        fputs("Could not open the URL.\n", stderr);
    }
    libcocoa_pool_drain(pool);
    return opened ? EXIT_SUCCESS : EXIT_FAILURE;
}
