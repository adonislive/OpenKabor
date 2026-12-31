// Image.h -- eqmain's loaded pictures and screen colors (0x1000a500..0x1000a93b). surface_background and GetRGB16 are the DLL's own names, from its
// error texts; the others are ours. The functions that UI uses too are declared in UI.h, surface_release in Surface.h.
#ifndef IMAGE_H
#define IMAGE_H

#include "UI.h"
#include "Errors.h"

struct UICachedImage {                  // 8 bytes
    const wchar_t *name;                // +0x00
    UISurface *image;                   // +0x04: 0 until it is first used
};

extern UICachedImage cachedImages[0x1a];  // 0x10055f08: the pictures that stay loaded
// the screen's pixels: bits of red, green and blue; the names are ours
#define PIXELFORMAT_555 0
#define PIXELFORMAT_565 1
#define PIXELFORMAT_OTHER 2
extern int pixelFormat;                   // 0x1005e198: the screen's pixels, a PIXELFORMAT_ word
#include "LocalizedText.h"

void __cdecl surface_background(UISurface *surface, const wchar_t *name, int bitsPerPixel);
void __cdecl surface_darkenrect(UISurface *surface, int x, int y, int width, int height);

#endif
