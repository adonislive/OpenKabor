#include <stdlib.h>
#include "UI.h"

// 0x10008f40 surface_create (the DLL's own name, from its error text) -- makes an off-screen surface and puts it into surfaces. Magenta is its color key;
// what it shows at first isn't set. bitsPerPixel is only noted. Returns 0 when there is no memory; when DirectDraw refuses, the program ends
UISurface * __cdecl surface_create(int width, int height, int bitsPerPixel)
{
    UISurface *surface;
    DDSURFACEDESC description;
    DDCOLORKEY key;

    surface = (UISurface *)malloc(sizeof(UISurface));
    if (surface != 0) {
        surface->width = width;
        surface->height = height;
        surface->bitsPerPixel = bitsPerPixel;
        initializeLinkedList(&surface->children);
        ZeroMemory(&description, sizeof(description));
        description.dwSize = sizeof(description);
        description.dwWidth = width;
        description.dwHeight = height;
        description.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN;
        description.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH;
        if (uiDirectDraw->CreateSurface(&description, &surface->surface, 0) != 0) {   // 0x1005e170
            showErrorMessageAndExit(eqText.strings[ERROR_SURFACE_CREATE_FAILED]);   // 0x1007ff60
            free(surface);
            return 0;
        }
        surface->front = 0;
        key.dwColorSpaceLowValue = convertRGBToPixelFormat(0xff, 0, 0xff);
        key.dwColorSpaceHighValue = convertRGBToPixelFormat(0xff, 0, 0xff);
        surface->surface->SetColorKey(DDCKEY_SRCBLT, &key);
        surface->surface->SetColorKey(DDCKEY_DESTBLT, &key);
        insertLinkedListNodeBefore(&surfaces, 0, surface);   // 0x1005e188
        surfaceBytes += width * height * 2;   // 0x1005e1b4
    }
    return surface;
}
