#import "libcocoa/appkit/text_input_client.h"
#include "libcocoa/input_view.h"

static unsigned input_modifiers(NSEventModifierFlags flags)
{
    unsigned result = 0;
    if (flags & NSEventModifierFlagShift) result |= LIBCOCOA_MODIFIER_SHIFT;
    if (flags & NSEventModifierFlagControl) result |= LIBCOCOA_MODIFIER_CONTROL;
    if (flags & NSEventModifierFlagOption) result |= LIBCOCOA_MODIFIER_OPTION;
    if (flags & NSEventModifierFlagCommand) result |= LIBCOCOA_MODIFIER_COMMAND;
    return result;
}

@interface LibcocoaInputView : NSView {
@public
    libcocoa_input_view_callbacks callbacks;
    void *context;
    __weak LibcocoaTextInputClient *input;
    BOOL focused;
}
- (void)updateFocus:(BOOL)responder;
@end

@implementation LibcocoaInputView
- (BOOL)isFlipped { return YES; }
- (BOOL)acceptsFirstResponder { return context != NULL; }
- (BOOL)acceptsFirstMouse:(NSEvent *)event { (void)event; return YES; }
- (NSTextInputContext *)inputContext { return input.textInputContext; }

- (void)updateFocus:(BOOL)responder
{
    const BOOL next = context && responder && self.window.isKeyWindow;
    if (next == focused) return;
    focused = next;
    if (context && callbacks.focus) callbacks.focus(context, next);
}

- (BOOL)becomeFirstResponder
{
    const BOOL accepted = [super becomeFirstResponder];
    if (accepted) [self updateFocus:YES];
    return accepted;
}

- (BOOL)resignFirstResponder
{
    const BOOL accepted = [super resignFirstResponder];
    if (accepted) [self updateFocus:NO];
    return accepted;
}

- (void)windowKeyChanged:(NSNotification *)notification
{
    (void)notification;
    [self updateFocus:self.window.firstResponder == self];
}

- (void)viewDidMoveToWindow
{
    [super viewDidMoveToWindow];
    NSNotificationCenter *center = NSNotificationCenter.defaultCenter;
    [center removeObserver:self];
    if (!context || !self.window) return;
    for (NSNotificationName name in @[NSWindowDidBecomeKeyNotification, NSWindowDidResignKeyNotification]) {
        [center addObserver:self selector:@selector(windowKeyChanged:) name:name object:self.window];
    }
}

- (BOOL)offerKey:(NSEvent *)event
{
    if (!context || !callbacks.key) return NO;
    NSString *characters = event.charactersIgnoringModifiers ?: @"";
    const libcocoa_input_key key = {event.keyCode, input_modifiers(event.modifierFlags),
                                    characters.UTF8String ?: "", event.isARepeat};
    return callbacks.key(context, &key);
}

- (BOOL)performKeyEquivalent:(NSEvent *)event
{
    if (self.window.firstResponder == self && event.type == NSEventTypeKeyDown && [self offerKey:event]) return YES;
    return [super performKeyEquivalent:event];
}

- (void)keyDown:(NSEvent *)event
{
    if (input && [input handleEvent:event]) return;
    if (![self offerKey:event]) [super keyDown:event];
}

/* Key binding actions arrive here from the text input client. */
- (BOOL)tryToPerform:(SEL)action with:(id)object
{
    if (action && context && callbacks.command && callbacks.command(context, sel_getName(action))) return YES;
    return [super tryToPerform:action with:object];
}

/* Standard Edit menu items reach the first responder directly. */
- (void)perform:(const char *)name { if (context && callbacks.command) callbacks.command(context, name); }
- (void)selectAll:(id)sender { (void)sender; [self perform:"selectAll:"]; }
- (void)cut:(id)sender { (void)sender; [self perform:"cut:"]; }
- (void)copy:(id)sender { (void)sender; [self perform:"copy:"]; }
- (void)paste:(id)sender { (void)sender; [self perform:"paste:"]; }
- (void)undo:(id)sender { (void)sender; [self perform:"undo:"]; }
- (void)redo:(id)sender { (void)sender; [self perform:"redo:"]; }

- (void)pointer:(libcocoa_input_pointer_kind)kind event:(NSEvent *)event
{
    if (!context || !callbacks.pointer) return;
    const NSPoint point = [self convertPoint:event.locationInWindow fromView:nil];
    const libcocoa_input_pointer pointer = {kind, point.x, point.y, input_modifiers(event.modifierFlags),
                                            (int)event.clickCount};
    callbacks.pointer(context, &pointer);
}

- (void)mouseDown:(NSEvent *)event
{
    if (!context) return;
    [self.window makeFirstResponder:self];
    if (input && [input handleEvent:event]) return;
    [self pointer:LIBCOCOA_INPUT_POINTER_DOWN event:event];
}

- (void)mouseDragged:(NSEvent *)event
{
    if (input && [input handleEvent:event]) return;
    [self pointer:LIBCOCOA_INPUT_POINTER_DRAG event:event];
}

- (void)mouseUp:(NSEvent *)event
{
    if (input && [input handleEvent:event]) return;
    [self pointer:LIBCOCOA_INPUT_POINTER_UP event:event];
}

- (void)scrollWheel:(NSEvent *)event
{
    if (!context || !callbacks.scroll) {
        [super scrollWheel:event];
        return;
    }
    const NSPoint point = [self convertPoint:event.locationInWindow fromView:nil];
    const libcocoa_input_scroll scroll = {point.x, point.y, event.scrollingDeltaX, event.scrollingDeltaY,
                                          event.hasPreciseScrollingDeltas, input_modifiers(event.modifierFlags)};
    callbacks.scroll(context, &scroll);
}

- (void)resetCursorRects
{
    [self addCursorRect:self.bounds cursor:NSCursor.IBeamCursor];
}
@end

libcocoa_ref libcocoa_input_view_create(const libcocoa_input_view_callbacks *callbacks, void *context)
{
    if (!NSThread.isMainThread || !callbacks || !context) return NULL;
    LibcocoaInputView *view = [[LibcocoaInputView alloc] initWithFrame:NSZeroRect];
    if (!view) return NULL;
    view->callbacks = *callbacks;
    view->context = context;
    view.autoresizingMask = NSViewWidthSizable | NSViewHeightSizable;
    return (__bridge_retained libcocoa_ref)view;
}

bool libcocoa_input_view_attach(libcocoa_ref ref, libcocoa_ref host)
{
    LibcocoaInputView *view = (__bridge LibcocoaInputView *)ref;
    id parent = (__bridge id)host;
    if (!view || !view->context || view.superview || ![parent isKindOfClass:NSView.class]) return false;
    view.frame = [parent bounds];
    [parent addSubview:view positioned:NSWindowAbove relativeTo:nil];
    return true;
}

void libcocoa_input_view_set_text_input(libcocoa_ref view, libcocoa_ref input)
{
    ((__bridge LibcocoaInputView *)view)->input = (__bridge LibcocoaTextInputClient *)input;
}

bool libcocoa_input_view_take_focus(libcocoa_ref ref)
{
    LibcocoaInputView *view = (__bridge LibcocoaInputView *)ref;
    return view.window && [view.window makeFirstResponder:view];
}

void libcocoa_input_view_invalidate(libcocoa_ref ref)
{
    LibcocoaInputView *view = (__bridge LibcocoaInputView *)ref;
    if (!view) return;
    view->context = NULL;
    view->input = nil;
    [NSNotificationCenter.defaultCenter removeObserver:view];
    [view removeFromSuperview];
}
