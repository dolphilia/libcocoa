#ifndef LIBCOCOA_SEARCH_FIELD_H
#define LIBCOCOA_SEARCH_FIELD_H

#include "native.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Main thread, macOS 10.10+. Returns an owned NSSearchField. The optional
 * UTF-8 placeholder is copied. Invalid UTF-8 returns NULL. */
libcocoa_ref libcocoa_search_field_create(const char *placeholder);

typedef void (*libcocoa_search_callback)(void *context, const char *query);
/* Receives search actions, including edits while typing. Query is UTF-8,
 * borrowed during the callback and empty after clearing the field.
 * Keep context alive while registered. Passing NULL removes the callback. */
bool libcocoa_search_field_set_callback(libcocoa_ref field, libcocoa_search_callback callback, void *context);
/* When enabled, waits for the user to submit the whole query rather than
 * sending it as they type. Newly created fields send changes immediately. */
bool libcocoa_search_field_set_submit_only(libcocoa_ref field, bool submit_only);

#ifdef __cplusplus
}
#endif

#endif
