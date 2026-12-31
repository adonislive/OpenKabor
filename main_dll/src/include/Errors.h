// Errors.h -- the error message that ends the client (0x100338e0). The names are ours.
#ifndef ERRORS_H
#define ERRORS_H

#include <stddef.h>

void __cdecl showErrorMessageAndExit(const wchar_t *message, ...);

#include "LocalizedText.h"
extern wchar_t fatalErrorText[];        // 0x101c0710: why the DLL must stop; cleanupGameResources shows it

// outside this module
void __cdecl cleanupGameResources(bool destroyWindow);

#endif
