#include <wchar.h>
#include "UI.h"

// 0x10001000 -- gets the banner's pictures and draws them at the top of the screen, 640 by 49; keeps what was there. Returns true when they are ready.
// Mistake of the DLL: for the server list the argument name comes from getLocalizedImageName; in another language it has fr_ (or the
// like) in front and matches neither picture here. Then the first call returns false, and later ones true without the text's background
bool __cdecl banner_open(const wchar_t *name)
{
    if (bannerImage == 0) {   // 0x1005e024
        bannerImage = surface_load_cached(name, 0x10);   // 0x1005e024
        if (bannerImage == 0)   // 0x1005e024
            return false;
        if (wcscmp(L"chattop1.bmp", name) == 0)
            bannerOverlay = surface_load_cached(getLocalizedImageName(L"chattop1_overlay.bmp"), 0x10);   // 0x1005e028
        else if (wcscmp(L"sbanner.bmp", name) == 0)
            bannerOverlay = surface_load_cached(getLocalizedImageName(L"sbanner_overlay.bmp"), 0x10);   // 0x1005e028
        else
            return false;
        bannerTextBackground = surface_create(0x182, 0x13, 0x10);   // 0x1005e02c
        if (bannerTextBackground == 0) {   // 0x1005e02c
            banner_close();
            return false;
        }
        surface_blit(bannerTextBackground, 0, 0, bannerImage, 0x16, 0x14, 0x182, 0x13, 0);   // 0x1005e02c, 0x1005e024
        bannerSavedScreen = surface_create(0x280, 0x31, 0x10);   // 0x1005e030
        if (bannerSavedScreen == 0) {   // 0x1005e030
            banner_close();
            return false;
        }
        surface_blit(bannerSavedScreen, 0, 0, screenSurface, 0, 0, 0x280, 0x31, 0);   // 0x1005e030, 0x1005e1b0
        surface_blit(screenSurface, 0, 0, bannerImage, 0, 0, 0x280, 0x31, 0);   // 0x1005e1b0, 0x1005e024
        surface_blit(screenSurface, 0, 0, bannerOverlay, 0, 0, bannerOverlay->width, bannerOverlay->height,   // 0x1005e1b0, 0x1005e028
                     UIBLIT_TRANSPARENT);
    }
    return true;
}
