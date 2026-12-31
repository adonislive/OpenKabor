#include <string.h>
#include "IntroVideo.h"

// 0x10025fc0 -- draws the video's next picture. While the window doesn't have the focus the video stands still, but 0x10025db0 counts the picture all
// the same
void __cdecl drawNextVideoFrame(HWND window, void *picture)
{
    if (GetFocus() == window) {
        if (introVideo->NewPalette)   // 0x101c0d18
            SmackBlitSetPalette(introBlitter, introVideo->Palette, introVideo->PalType);   // 0x101c0d18, 0x101c0d1c
        SmackDoFrame(introVideo);   // 0x101c0d18

        DDSURFACEDESC desc;
        memset(&desc, 0, sizeof(desc));
        desc.dwSize = sizeof(desc);
        while (screenSurface->surface->Lock(0, &desc, DDLOCK_WAIT, 0) == DDERR_SURFACELOST)   // 0x1005e1b0
            screenSurface->surface->Restore();   // 0x1005e1b0
        screenSurface->pixels = desc.lpSurface;   // 0x1005e1b0
        screenSurface->pitch = desc.lPitch;   // 0x1005e1b0
        while (SmackToBufferRect(introVideo, SMACKSURFACEFAST))   // 0x101c0d18
            SmackBlit(introBlitter, screenSurface->pixels, screenSurface->pitch, introVideo->LastRectx,   // 0x101c0d1c, 0x1005e1b0, 0x101c0d18
                introVideo->LastRecty, picture, introVideo->Width, introVideo->LastRectx, introVideo->LastRecty,   // 0x101c0d18
                introVideo->LastRectw, introVideo->LastRecth);   // 0x101c0d18
        screenSurface->surface->Unlock(0);   // 0x1005e1b0
        SmackNextFrame(introVideo);   // 0x101c0d18
    }
}
