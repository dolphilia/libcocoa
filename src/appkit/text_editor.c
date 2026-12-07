#include "libcocoa/text_editor.h"
#include "libcocoa/common/types.h"
#include "libcocoa/interface.h"
#include "libcocoa/appkit/menu.h"

static bool is_text_view(libcocoa_ref editor)
{
    return ((BOOL (*)(id, SEL, Class))objc_msgSend)((id)editor,
        sel_registerName("isKindOfClass:"), objc_getClass("NSTextView"));
}

static CFStringRef editor_string(libcocoa_ref editor)
{
    return (CFStringRef)((id (*)(id, SEL))objc_msgSend)((id)editor, sel_registerName("string"));
}

static bool is_boundary(CFStringRef text, size_t index, size_t length)
{
    return index == length ||
        CFStringGetRangeOfComposedCharactersAtIndex(text, (CFIndex)index).location == (CFIndex)index;
}

static bool valid_range(CFStringRef text, libcocoa_text_range range)
{
    size_t length = (size_t)CFStringGetLength(text);
    return range.location <= length && range.length <= length - range.location &&
        is_boundary(text, range.location, length) &&
        is_boundary(text, range.location + range.length, length);
}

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
    if (!is_text_view(editor)) {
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

bool libcocoa_text_editor_show_find_bar(libcocoa_ref editor)
{
    SEL use_bar = sel_registerName("setUsesFindBar:");
    SEL find = sel_registerName("performTextFinderAction:");
    Class cls = objc_getClass("NSTextView");
    if (!is_text_view(editor) || !class_getInstanceMethod(cls, use_bar) ||
        !class_getInstanceMethod(cls, find)) {
        return false;
    }
    id (*get_object)(id, SEL) = (id (*)(id, SEL))objc_msgSend;
    id scroll = get_object((id)editor, sel_registerName("enclosingScrollView"));
    if (!scroll || !get_object(scroll, sel_registerName("window"))) {
        return false;
    }

    id empty = (id)CFSTR("");
    id sender = NSMenuItem_initWithTitle(NSMenuItem_alloc(), empty, find, empty);
    if (!sender) {
        return false;
    }
    const NSInteger show_find_interface = 1; /* NSTextFinderActionShowFindInterface */
    ((void (*)(id, SEL, NSInteger))objc_msgSend)(
        sender, sel_registerName("setTag:"), show_find_interface);
    ((void (*)(id, SEL, BOOL))objc_msgSend)((id)editor, use_bar, YES);
    ((void (*)(id, SEL, id))objc_msgSend)((id)editor, find, sender);
    libcocoa_release((libcocoa_ref)sender);
    return true;
}

bool libcocoa_text_editor_selection(libcocoa_ref editor, libcocoa_text_range *selection)
{
    if (!selection || !is_text_view(editor)) {
        return false;
    }
    libcocoa_text_range range = ((libcocoa_text_range (*)(id, SEL))objc_msgSend)(
        (id)editor, sel_registerName("selectedRange"));
    if (range.location == LIBCOCOA_TEXT_NOT_FOUND) {
        return false;
    }
    *selection = range;
    return true;
}

bool libcocoa_text_editor_select(libcocoa_ref editor, libcocoa_text_range selection)
{
    if (!is_text_view(editor) || !valid_range(editor_string(editor), selection)) {
        return false;
    }
    ((void (*)(id, SEL, libcocoa_text_range))objc_msgSend)(
        (id)editor, sel_registerName("setSelectedRange:"), selection);
    return true;
}

bool libcocoa_text_editor_replace_selection(libcocoa_ref editor, const char *replacement)
{
    libcocoa_text_range selection;
    if (!replacement || !libcocoa_text_editor_selection(editor, &selection) ||
        !valid_range(editor_string(editor), selection) ||
        !((BOOL (*)(id, SEL))objc_msgSend)((id)editor, sel_registerName("isEditable"))) {
        return false;
    }
    libcocoa_ref text = libcocoa_string_from_utf8(replacement);
    if (!text) {
        return false;
    }
    ((void (*)(id, SEL, id, libcocoa_text_range))objc_msgSend)(
        (id)editor, sel_registerName("insertText:replacementRange:"), (id)text, selection);
    return true;
}
