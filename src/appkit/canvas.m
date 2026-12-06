#import <AppKit/AppKit.h>
#import <objc/runtime.h>

#include "libcocoa/canvas.h"

@interface LibcocoaCanvas : NSView {
@public
    libcocoa_canvas_callbacks callbacks;
    void *context;
    bool opaque;
}
- (NSArray *)childrenFor:(uint32_t)identifier selected:(bool)selected;
@end

static bool translate_key(unsigned short key_code, libcocoa_key *key)
{
    switch (key_code) {
        case 48: *key = LIBCOCOA_KEY_TAB; return true;
        case 49: *key = LIBCOCOA_KEY_SPACE; return true;
        case 36: case 76: *key = LIBCOCOA_KEY_ENTER; return true;
        case 53: *key = LIBCOCOA_KEY_ESCAPE; return true;
        case 123: *key = LIBCOCOA_KEY_LEFT; return true;
        case 124: *key = LIBCOCOA_KEY_RIGHT; return true;
        case 125: *key = LIBCOCOA_KEY_DOWN; return true;
        case 126: *key = LIBCOCOA_KEY_UP; return true;
        default: return false;
    }
}

@implementation LibcocoaCanvas {
    NSTrackingArea *_tracking;
}

- (void)dealloc { [NSNotificationCenter.defaultCenter removeObserver:self]; }
- (BOOL)isFlipped { return YES; }
- (BOOL)isOpaque { return opaque; }
- (BOOL)acceptsFirstResponder { return YES; }

- (void)layoutContents
{
    if (context && callbacks.resize) {
        callbacks.resize(context, NSWidth(self.bounds), NSHeight(self.bounds));
    }
}

- (void)setFrameSize:(NSSize)size
{
    [super setFrameSize:size];
    [self layoutContents];
}

- (void)viewWillMoveToWindow:(NSWindow *)window
{
    if (self.window) [NSNotificationCenter.defaultCenter removeObserver:self name:nil object:self.window];
    [super viewWillMoveToWindow:window];
}

- (void)viewDidMoveToWindow
{
    [super viewDidMoveToWindow];
    NSWindow *window = self.window;
    if (!window) return;
    NSNotificationCenter *center = NSNotificationCenter.defaultCenter;
    [center addObserver:self selector:@selector(blurred:) name:NSWindowDidResignKeyNotification object:window];
    [center addObserver:self selector:@selector(focused:) name:NSWindowDidBecomeKeyNotification object:window];
    [self layoutContents];
}

- (void)blurred:(NSNotification *)note
{
    (void)note;
    if (context && callbacks.focus) callbacks.focus(context, false);
}

- (void)focused:(NSNotification *)note
{
    (void)note;
    if (context && callbacks.focus) callbacks.focus(context, true);
}

- (BOOL)resignFirstResponder
{
    [self blurred:nil];
    return [super resignFirstResponder];
}

- (void)drawRect:(NSRect)dirty
{
    if (context && callbacks.draw) {
        callbacks.draw(context, libcocoa_drawing_current(), (libcocoa_drawing_rect){
            NSMinX(dirty), NSMinY(dirty), NSWidth(dirty), NSHeight(dirty)
        });
    }
}

- (void)updateTrackingAreas
{
    [super updateTrackingAreas];
    if (_tracking) [self removeTrackingArea:_tracking];
    _tracking = [[NSTrackingArea alloc] initWithRect:NSZeroRect
        options:NSTrackingInVisibleRect | NSTrackingActiveInKeyWindow | NSTrackingMouseMoved |
                NSTrackingMouseEnteredAndExited | NSTrackingEnabledDuringMouseDrag owner:self userInfo:nil];
    [self addTrackingArea:_tracking];
}

- (void)pointer:(libcocoa_pointer_event)kind event:(NSEvent *)event
{
    if (context && callbacks.pointer) {
        const NSPoint position = [self convertPoint:event.locationInWindow fromView:nil];
        callbacks.pointer(context, kind, position.x, position.y);
    }
}

- (void)mouseDown:(NSEvent *)event
{
    [self.window makeFirstResponder:self];
    [self pointer:LIBCOCOA_POINTER_DOWN event:event];
}
- (void)mouseUp:(NSEvent *)event { [self pointer:LIBCOCOA_POINTER_UP event:event]; }
- (void)mouseDragged:(NSEvent *)event { [self pointer:LIBCOCOA_POINTER_MOVE event:event]; }
- (void)mouseMoved:(NSEvent *)event { [self pointer:LIBCOCOA_POINTER_MOVE event:event]; }
- (void)mouseEntered:(NSEvent *)event { [self pointer:LIBCOCOA_POINTER_MOVE event:event]; }
- (void)mouseExited:(NSEvent *)event { [self pointer:LIBCOCOA_POINTER_LEAVE event:event]; }

- (bool)handleKey:(NSEvent *)event down:(bool)down
{
    libcocoa_key key;
    if (!context || !callbacks.key || !translate_key(event.keyCode, &key)) return false;
    const NSEventModifierFlags flags = event.modifierFlags;
    const bool shift = (flags & NSEventModifierFlagShift) != 0;
    const bool modified = (flags & (NSEventModifierFlagCommand | NSEventModifierFlagControl | NSEventModifierFlagOption)) != 0;
    return callbacks.key(context, key, down, shift, modified, event.isARepeat);
}

- (void)keyDown:(NSEvent *)event { if (![self handleKey:event down:true]) [super keyDown:event]; }
- (void)keyUp:(NSEvent *)event { if (![self handleKey:event down:false]) [super keyUp:event]; }

- (NSArray *)childrenFor:(uint32_t)identifier selected:(bool)selected
{
    if (!context || !callbacks.child) return @[];
    NSMutableArray *children = [NSMutableArray array];
    for (size_t index = 0; ; ++index) {
        id child = (__bridge id)callbacks.child(context, identifier, selected, index);
        if (!child) break;
        if ([child isAccessibilityElement]) [children addObject:child];
    }
    return children;
}

- (BOOL)isAccessibilityElement { return context && callbacks.child; }
- (NSAccessibilityRole)accessibilityRole { return NSAccessibilityGroupRole; }
- (NSArray *)accessibilityChildren { return [self childrenFor:0 selected:false]; }
- (id)accessibilityFocusedUIElement
{
    if (!context || !callbacks.focused_element) return self;
    return (__bridge id)callbacks.focused_element(context) ?: self;
}
- (id)accessibilityHitTest:(NSPoint)point
{
    if (!context || !callbacks.hit_test) return self;
    const NSPoint local = [self convertPoint:[self.window convertPointFromScreen:point] fromView:nil];
    return (__bridge id)callbacks.hit_test(context, local.x, local.y) ?: self;
}
@end

@interface LibcocoaCanvasElement : NSAccessibilityElement
@property(nonatomic, weak) LibcocoaCanvas *canvas;
@property(nonatomic) uint32_t identifier;
@property(nonatomic) libcocoa_accessibility_role role;
- (bool)info:(libcocoa_accessibility_info *)info;
@end

@implementation LibcocoaCanvasElement
- (bool)info:(libcocoa_accessibility_info *)info
{
    LibcocoaCanvas *canvas = self.canvas;
    return canvas && canvas->context && canvas->callbacks.accessibility_info &&
           canvas->callbacks.accessibility_info(canvas->context, self.identifier, info);
}
- (BOOL)isAccessibilityElement
{
    libcocoa_accessibility_info info = {0};
    return self.canvas.window && [self info:&info];
}
- (NSRect)accessibilityFrame
{
    libcocoa_accessibility_info info = {0};
    LibcocoaCanvas *canvas = self.canvas;
    if (!canvas.window || ![self info:&info]) return NSZeroRect;
    return NSAccessibilityFrameInView(canvas,
        NSMakeRect(info.bounds.x, info.bounds.y, info.bounds.width, info.bounds.height));
}
- (NSString *)accessibilityLabel
{
    libcocoa_accessibility_info info = {0};
    return [self info:&info] && info.label ? @(info.label) : nil;
}
- (BOOL)isAccessibilityEnabled
{
    libcocoa_accessibility_info info = {0};
    return [self info:&info] && info.enabled;
}
- (id)accessibilityParent
{
    libcocoa_accessibility_info info = {0};
    if (![self info:&info]) return nil;
    return (__bridge id)info.parent ?: self.canvas;
}
@end

@interface LibcocoaCanvasGroup : LibcocoaCanvasElement
@end

@implementation LibcocoaCanvasGroup
- (NSArray *)accessibilityChildren { return [self.canvas childrenFor:self.identifier selected:false]; }
- (NSArray *)accessibilitySelectedChildren { return [self.canvas childrenFor:self.identifier selected:true]; }
@end

@interface LibcocoaCanvasAction : LibcocoaCanvasElement
@end

@implementation LibcocoaCanvasAction
- (BOOL)isAccessibilityFocused
{
    libcocoa_accessibility_info info = {0};
    return [self info:&info] && info.focused;
}
- (void)setAccessibilityFocused:(BOOL)focused
{
    LibcocoaCanvas *canvas = self.canvas;
    if (focused && self.isAccessibilityEnabled && canvas->callbacks.focus_element)
        canvas->callbacks.focus_element(canvas->context, self.identifier);
}
- (BOOL)accessibilityPerformPress
{
    LibcocoaCanvas *canvas = self.canvas;
    return self.isAccessibilityEnabled && canvas->callbacks.press_element &&
           canvas->callbacks.press_element(canvas->context, self.identifier);
}
- (id)accessibilityValue
{
    libcocoa_accessibility_info info = {0};
    return [self info:&info] && self.role != LIBCOCOA_AX_BUTTON ? @(info.checked ? 1 : 0) : nil;
}
- (BOOL)isAccessibilitySelectorAllowed:(SEL)selector
{
    if (selector == @selector(accessibilityPerformPress) || selector == @selector(setAccessibilityFocused:))
        return self.isAccessibilityEnabled;
    return [super isAccessibilitySelectorAllowed:selector];
}
@end

@interface LibcocoaCanvasText : LibcocoaCanvasElement
@end

@implementation LibcocoaCanvasText
- (id)accessibilityValue
{
    libcocoa_accessibility_info info = {0};
    return [self info:&info] && info.text ? @(info.text) : nil;
}
@end

libcocoa_ref libcocoa_canvas_create(double width, double height,
                                    const libcocoa_canvas_callbacks *callbacks, void *context)
{
    LibcocoaCanvas *canvas = [[LibcocoaCanvas alloc] initWithFrame:NSMakeRect(0, 0, width, height)];
    if (!canvas) return NULL;
    canvas->callbacks = *callbacks;
    canvas->context = context;
    canvas->opaque = true;
    return (__bridge_retained libcocoa_ref)canvas;
}

void libcocoa_canvas_set_opaque(libcocoa_ref canvas, bool opaque)
{
    LibcocoaCanvas *native = (__bridge LibcocoaCanvas *)canvas;
    if (!native || native->opaque == opaque) return;
    native->opaque = opaque;
    native.needsDisplay = YES;
}

void libcocoa_canvas_invalidate(libcocoa_ref canvas)
{
    LibcocoaCanvas *native = (__bridge LibcocoaCanvas *)canvas;
    if (native) native->context = NULL;
}

void libcocoa_canvas_redraw(libcocoa_ref canvas) { ((__bridge NSView *)canvas).needsDisplay = YES; }
bool libcocoa_canvas_key_window(libcocoa_ref canvas) { return ((__bridge NSView *)canvas).window.isKeyWindow; }

bool libcocoa_canvas_focused(libcocoa_ref canvas)
{
    NSView *view = (__bridge NSView *)canvas;
    return view.window.isKeyWindow && view.window.firstResponder == view;
}

void libcocoa_canvas_take_focus(libcocoa_ref canvas)
{
    NSView *view = (__bridge NSView *)canvas;
    [view.window makeFirstResponder:view];
}

void libcocoa_window_set_content(libcocoa_ref window, libcocoa_ref content)
{
    ((__bridge NSWindow *)window).contentView = (__bridge NSView *)content;
}

libcocoa_ref libcocoa_canvas_ax_element(libcocoa_ref canvas, uint32_t identifier, libcocoa_accessibility_role role)
{
    const NSAccessibilityRole roles[] = {NSAccessibilityCheckBoxRole, NSAccessibilityRadioGroupRole,
        NSAccessibilityRadioButtonRole, NSAccessibilityButtonRole, NSAccessibilityStaticTextRole};
    if (role < 0 || (size_t)role >= sizeof(roles) / sizeof(roles[0])) return NULL;
    LibcocoaCanvasElement *element;
    if (role == LIBCOCOA_AX_RADIO_GROUP) element = [LibcocoaCanvasGroup new];
    else if (role == LIBCOCOA_AX_STATIC_TEXT) element = [LibcocoaCanvasText new];
    else element = [LibcocoaCanvasAction new];
    element.canvas = (__bridge LibcocoaCanvas *)canvas;
    element.identifier = identifier;
    element.role = role;
    element.accessibilityRole = roles[role];
    return (__bridge_retained libcocoa_ref)element;
}

void libcocoa_ax_post(libcocoa_ref element, libcocoa_accessibility_event event)
{
    const NSAccessibilityNotificationName names[] = {NSAccessibilityFocusedUIElementChangedNotification,
        NSAccessibilityValueChangedNotification, NSAccessibilitySelectedChildrenChangedNotification};
    if (element && event >= 0 && (size_t)event < sizeof(names) / sizeof(names[0])) {
        NSAccessibilityPostNotification((__bridge id)element, names[event]);
    }
}

@interface LibcocoaAXMenuFocus : NSObject
@property(nonatomic, strong) NSArray *menus;
@property(nonatomic, strong) id selected;
@end

@implementation LibcocoaAXMenuFocus
@end

static char menu_focus_key;

void libcocoa_ax_close_menu_focus(libcocoa_ref reference, size_t keep)
{
    NSView *view = (__bridge NSView *)reference;
    if (!view) return;
    LibcocoaAXMenuFocus *focus = objc_getAssociatedObject(view, &menu_focus_key);
    NSArray *before = focus.menus;
    if (keep >= before.count) return;

    focus.menus = [before subarrayWithRange:NSMakeRange(0, keep)];
    focus.selected = nil;
    if (!keep) objc_setAssociatedObject(view, &menu_focus_key, nil, OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    for (NSUInteger i = before.count; i > keep; --i)
        NSAccessibilityPostNotification(before[i - 1], (NSString *)kAXMenuClosedNotification);
}

static NSArray *menu_path(NSView *view, id focused)
{
    NSMutableArray *menus = [NSMutableArray array];
    NSHashTable *visited = [NSHashTable hashTableWithOptions:NSPointerFunctionsObjectPointerPersonality];
    for (id node = focused; node && node != view && ![visited containsObject:node];
         node = [node accessibilityParent]) {
        if (![node respondsToSelector:@selector(accessibilityParent)] ||
            ![node respondsToSelector:@selector(accessibilityRole)]) break;
        [visited addObject:node];
        if ([[node accessibilityRole] isEqualToString:NSAccessibilityMenuRole]) [menus addObject:node];
    }
    return [[menus reverseObjectEnumerator] allObjects];
}

void libcocoa_ax_sync_menu_focus(libcocoa_ref reference, bool track)
{
    NSView *view = (__bridge NSView *)reference;
    if (!view) return;

    LibcocoaAXMenuFocus *previous = objc_getAssociatedObject(view, &menu_focus_key);
    id focused = track ? [view accessibilityFocusedUIElement] : nil;
    NSArray *current = focused ? menu_path(view, focused) : @[];
    id selected = current.count && [[focused accessibilityRole] isEqualToString:NSAccessibilityMenuItemRole]
        ? focused : nil;

    NSArray *before = previous.menus;
    NSUInteger common = 0;
    while (common < before.count && common < current.count && before[common] == current[common]) ++common;

    id before_selection = previous.selected;
    if (common != before.count || common != current.count || before_selection != selected) {
        libcocoa_ax_close_menu_focus(reference, common);
        LibcocoaAXMenuFocus *next = current.count ? [LibcocoaAXMenuFocus new] : nil;
        next.menus = current;
        next.selected = selected;
        objc_setAssociatedObject(view, &menu_focus_key, next, OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        for (NSUInteger i = common; i < current.count; ++i)
            NSAccessibilityPostNotification(current[i], (NSString *)kAXMenuOpenedNotification);
        if (selected && before_selection != selected)
            NSAccessibilityPostNotification(selected, (NSString *)kAXMenuItemSelectedNotification);
    }
}
