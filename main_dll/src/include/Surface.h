// Surface.h -- eqmain's surfaces (0x10008de0..0x10009f9b, surface_release at 0x1000a500): the record, the screen's color format and the
// functions that work on one surface. surface_blit, surface_lock, surface_create and surface_load are the DLL's own names, from its error texts;
// the others are ours.
#ifndef SURFACE_H
#define SURFACE_H

#include <windows.h>
#include "ddraw.h"
#include "LinkedList.h"

struct UISurface {
    int width;                          // +0x00
    int height;                         // +0x04
    int bitsPerPixel;                   // +0x08: always 16; nothing reads it
    IDirectDrawSurface *surface;        // +0x0c
    IDirectDrawSurface *front;          // +0x10: for the screen, the surface that the monitor shows; for the others 0
    void *pixels;                       // +0x14: its pixels while it is locked
    int pitch;                          // +0x18: the bytes from one row to the next while it is locked
    LinkedList children;                // +0x1c: the elements drawn on it
};

struct UIColorFormat {                  // one byte for each of blue, green and red
    RGBQUAD most;                       // +0x00: the color's largest value
    RGBQUAD loss;                       // +0x04: 8 less the color's bits
    RGBQUAD shift;                      // +0x08: the color's place in a pixel
};

extern UIColorFormat colorFormat;       // 0x1005e1a0: how the screen's pixels hold a color

// surface_blit's last argument; the names are ours. Magenta (0xff, 0, 0xff) is every surface's color key
#define UIBLIT_TRANSPARENT  1           // the source's magenta pixels are left out
#define UIBLIT_ONTO_KEY     2           // only onto magenta pixels; nothing passes it

bool __cdecl surface_blit(UISurface *to, int toX, int toY, UISurface *from, int fromX, int fromY, int width, int height, int flags);
bool __cdecl surface_lock(UISurface *surface);
void __cdecl surface_unlock(UISurface *surface);
UISurface * __cdecl surface_create(int width, int height, int bitsPerPixel);
UISurface * __cdecl surface_load(const wchar_t *name, int bitsPerPixel);
void __cdecl surface_release(UISurface *surface);

#endif
