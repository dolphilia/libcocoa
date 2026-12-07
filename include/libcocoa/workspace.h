#ifndef LIBCOCOA_WORKSPACE_H
#define LIBCOCOA_WORKSPACE_H

#include "native.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Opens an absolute NSURL through the system's default handler. The URL is
 * borrowed for the call. Returns false for NULL, relative URLs, or when
 * NSWorkspace cannot open the location. May be called from any thread
 * on macOS 10.6 and later. */
bool libcocoa_workspace_open_url(libcocoa_ref url);

#ifdef __cplusplus
}
#endif

#endif
