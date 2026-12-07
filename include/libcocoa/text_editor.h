#ifndef LIBCOCOA_TEXT_EDITOR_H
#define LIBCOCOA_TEXT_EDITOR_H

#include "native.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Main thread, macOS 10.14+. Creates an owned scroll view containing a
 * plain-text editor with native undo enabled. If supplied, editor receives
 * the borrowed NSTextView, or NULL on failure. */
libcocoa_ref libcocoa_text_editor_create(libcocoa_ref *editor);

/* Main thread. Perform one undo or redo in the editor's native history.
 * Returns false when the command is unavailable. */
bool libcocoa_text_editor_undo(libcocoa_ref editor);
bool libcocoa_text_editor_redo(libcocoa_ref editor);

/* Main thread, macOS 10.7+. Requests the find bar for an editor in a
 * window's scroll view. Returns false when the editor cannot host it. */
bool libcocoa_text_editor_show_find_bar(libcocoa_ref editor);

#ifdef __cplusplus
}
#endif

#endif
