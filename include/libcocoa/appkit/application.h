#ifndef LIBCOCOA_APPKIT_APPLICATION_H
#define LIBCOCOA_APPKIT_APPLICATION_H

#include "../common/types.h"

#ifdef __cplusplus
extern "C" {
#endif

#ifndef __OBJC__
typedef NSInteger NSApplicationActivationPolicy;
enum {
    NSApplicationActivationPolicyRegular    = 0,
    NSApplicationActivationPolicyAccessory  = 1,
    NSApplicationActivationPolicyProhibited = 2
};
#endif

typedef void (*NSApplicationDidFinishLaunchingCallback)(id app, void* context);

/* Returns the shared application as a borrowed reference. */
id NSApplication_sharedApplication(void);
void NSApplication_run(id app);
BOOL NSApplication_setActivationPolicy(id app, NSApplicationActivationPolicy policy);
void NSApplication_activateIgnoringOtherApps(id app, BOOL flag);
void NSApplication_finishLaunching(id app);
/* Register on the main thread before finishLaunching or run. Pass NULL to remove.
 * A second registration replaces the prior libcocoa callback. The app is borrowed
 * during the callback. Keep context valid while registered. Returns NO for a nil
 * app, a delegate already set by the caller, or allocation failure. */
BOOL NSApplication_setDidFinishLaunchingCallback(id app, NSApplicationDidFinishLaunchingCallback callback, void* context);
/* The application retains the menu. */
void NSApplication_setMainMenu(id app, id menu);

#ifdef __cplusplus
}
#endif

#endif
