#include "UI.h"

// 0x10001150 -- takes the banner away: puts back what the screen showed under it and frees its pictures
void __cdecl banner_close()
{
    if (bannerSavedScreen != 0) {   // 0x1005e030
        surface_blit(screenSurface, 0, 0, bannerSavedScreen, 0, 0, 0x280, 0x31, 0);   // 0x1005e1b0, 0x1005e030
        surface_release(bannerSavedScreen);   // 0x1005e030
    }
    if (bannerTextBackground != 0)   // 0x1005e02c
        surface_release(bannerTextBackground);   // 0x1005e02c
    if (bannerImage != 0)   // 0x1005e024
        surface_release(bannerImage);   // 0x1005e024
    if (bannerOverlay != 0)   // 0x1005e028
        surface_release(bannerOverlay);   // 0x1005e028
    bannerImage = 0;   // 0x1005e024
    bannerOverlay = 0;   // 0x1005e028
    bannerSavedScreen = 0;   // 0x1005e030
    bannerTextBackground = 0;   // 0x1005e02c
    bannerLineCount = 0;   // 0x1005e034
    bannerRunning = false;   // 0x1005e038
}
