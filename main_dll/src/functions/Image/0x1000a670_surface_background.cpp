#include "Image.h"

// 0x1000a670 surface_background (the DLL's own text) -- draws a picture over screenSurface, from its upper left corner. Mistake of the DLL: the argument
// surface isn't used, the picture always goes to screenSurface; no harm, because every caller passes that one
void __cdecl surface_background(UISurface *surface, const wchar_t *name, int bitsPerPixel)
{
    UISurface *image;

    image = surface_load_cached(name, bitsPerPixel);
    if (image == 0) {
        showErrorMessageAndExit(eqText.strings[ERROR_SURFACE_BACKGROUND_FAILED], name);   // 0x1007ff60
        return;
    }
    surface_blit(screenSurface, 0, 0, image, 0, 0, image->width, image->height, 0);   // 0x1005e1b0
    surface_release(image);
}
