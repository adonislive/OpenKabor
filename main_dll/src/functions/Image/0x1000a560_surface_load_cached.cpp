#include "Image.h"

// 0x1000a560 -- a picture as a new surface. The pictures in cachedImages are loaded once and copied from then on. Returns 0 when no pack has the
// picture. Shows an error and ends the program when there is no name or no memory
UISurface * __cdecl surface_load_cached(const wchar_t *name, int bitsPerPixel)
{
    UISurface *image;
    UISurface *surface;
    short i;

    if (name == 0) {
        showErrorMessageAndExit(eqText.strings[ERROR_NO_FILENAME]);   // 0x1007ff60
        return 0;
    }
    for (i = 0; i < 0x1a; i++) {
        if (wcsicmp(name, cachedImages[i].name) == 0) {   // 0x10055f08
            image = cachedImages[i].image;   // 0x10055f08
            if (image != 0) {
                surface = surface_create(image->width, image->height, 0x10);
                if (surface != 0)
                    surface_blit(surface, 0, 0, image, 0, 0, image->width, image->height, 0);
                else
                    showErrorMessageAndExit(eqText.strings[ERROR_SURFACE_LOAD_FAILED]);   // 0x1007ff60
            } else {
                surface = surface_load(name, bitsPerPixel);
                if (surface != 0) {
                    cachedImages[i].image = surface;   // 0x10055f08
                    image = surface;   // with surface_load's result put straight into image the bytes differ
                    surface = surface_create(image->width, image->height, 0x10);
                    if (surface != 0)
                        surface_blit(surface, 0, 0, image, 0, 0, image->width, image->height, 0);
                    else
                        showErrorMessageAndExit(eqText.strings[ERROR_SURFACE_LOAD_FAILED]);   // 0x1007ff60
                }
            }
            return surface;
        }
    }
    return surface_load(name, bitsPerPixel);
}
