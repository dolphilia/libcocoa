#ifndef LIBCOCOA_APPKIT_SAVE_PANEL_H
#define LIBCOCOA_APPKIT_SAVE_PANEL_H

#include "modal.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Applies to open and save panels. Configure before running the panel. */
void NSSavePanel_setDirectoryURL(id panel, id url);
/* Runs on the main thread and returns the AppKit modal response. */
NSModalResponse NSSavePanel_runModal(id panel);
/* Borrowed URL for a successful single selection. Read it after NSModalResponseOK. */
id NSSavePanel_URL(id panel);

#ifdef __cplusplus
}
#endif

#endif
