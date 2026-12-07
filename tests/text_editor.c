#include <libcocoa/libcocoa.h>
#include <libcocoa/text_editor.h>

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
    CHECK(!libcocoa_text_editor_undo(NULL));
    CHECK(!libcocoa_text_editor_redo(libcocoa_string_from_utf8("Not an editor")));
    libcocoa_ref editor = NULL;
    libcocoa_ref temporary = libcocoa_pool_create();
    libcocoa_ref scroll = libcocoa_text_editor_create(&editor);
    libcocoa_pool_drain(temporary);
    CHECK(scroll && editor);
    BOOL (*flag)(id, SEL) = (BOOL (*)(id, SEL))objc_msgSend;
    CHECK(flag((id)editor, sel_registerName("isEditable")));
    CHECK(flag((id)editor, sel_registerName("allowsUndo")));
    CHECK(!flag((id)editor, sel_registerName("isRichText")));
    CHECK(!libcocoa_text_editor_undo(editor));
    CHECK(!libcocoa_text_editor_redo(editor));
    CHECK(!libcocoa_text_editor_show_find_bar(NULL));
    CHECK(!libcocoa_text_editor_show_find_bar(libcocoa_string_from_utf8("Not an editor")));
    CHECK(!libcocoa_text_editor_show_find_bar(editor));
    libcocoa_release(scroll);
    libcocoa_pool_drain(pool);
    return EXIT_SUCCESS;
}
