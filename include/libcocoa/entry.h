#ifndef LIBCOCOA_ENTRY_H
#define LIBCOCOA_ENTRY_H

#include "native.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Main thread. Copies the current text from an ordinary NSTextField, such
 * as one made by libcocoa_control_entry. Includes uncommitted edits from
 * that field's active editor. The returned string is owned. Invalid fields,
 * masked entries and search fields return NULL. */
libcocoa_ref libcocoa_entry_copy_text(libcocoa_ref field);
/* Replaces the text with a copy of the given UTF-8 string. An empty string
 * clears the field. Invalid input leaves the previous text unchanged. */
bool libcocoa_entry_set_text(libcocoa_ref field, const char *text);

#ifdef __cplusplus
}
#endif

#endif
