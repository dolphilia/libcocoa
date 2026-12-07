#include "libcocoa/text_editor.h"
#include "libcocoa/common/types.h"
#include "libcocoa/interface.h"

libcocoa_ref libcocoa_text_editor_create(libcocoa_ref *editor)
{
    if (editor) {
        *editor = NULL;
    }
    Class cls = objc_getClass("NSTextView");
    if (!class_getClassMethod(cls, sel_registerName("scrollableTextView"))) {
        return NULL;
    }
    libcocoa_ref view = NULL;
    libcocoa_ref scroll = libcocoa_text_log(NULL, 13, 8, &view);
    if (!scroll || !view) {
        libcocoa_release(scroll);
        return NULL;
    }
    ((void (*)(id, SEL, BOOL))objc_msgSend)((id)view, sel_registerName("setEditable:"), YES);
    ((void (*)(id, SEL, BOOL))objc_msgSend)((id)view, sel_registerName("setAllowsUndo:"), YES);
    if (editor) {
        *editor = view;
    }
    return scroll;
}

static bool perform_history_action(libcocoa_ref editor, bool redo)
{
    if (!((BOOL (*)(id, SEL, Class))objc_msgSend)((id)editor,
        sel_registerName("isKindOfClass:"), objc_getClass("NSTextView"))) {
        return false;
    }
    id manager = ((id (*)(id, SEL))objc_msgSend)((id)editor, sel_registerName("undoManager"));
    BOOL (*get_flag)(id, SEL) = (BOOL (*)(id, SEL))objc_msgSend;
    if (!get_flag(manager, sel_registerName(redo ? "canRedo" : "canUndo")) ||
        get_flag(manager, sel_registerName("isUndoing")) || get_flag(manager, sel_registerName("isRedoing"))) {
        return false;
    }
    if (!redo && ((NSInteger (*)(id, SEL))objc_msgSend)(manager, sel_registerName("groupingLevel")) > 1) {
        return false;
    }
    ((void (*)(id, SEL))objc_msgSend)(manager, sel_registerName(redo ? "redo" : "undo"));
    return true;
}

bool libcocoa_text_editor_undo(libcocoa_ref editor)
{
    return perform_history_action(editor, false);
}

bool libcocoa_text_editor_redo(libcocoa_ref editor)
{
    return perform_history_action(editor, true);
}
