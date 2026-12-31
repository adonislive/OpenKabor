#include <stdlib.h>
#include "IntroVideo.h"
#include "DllMain.h"
#include "Image.h"

// 0x10025db0 -- plays eqintro.smk, from the game's folder or from the CD, until a key is pressed or the video ends. Does nothing when the file is
// missing, when the video is larger than the screen, or when the screen's pixels are neither 565 nor 555. The flags for SmackOpen and SmackBlitOpen
// are in smack.h. Mistake of the DLL: it compares the video's own size with the screen, though the video is drawn twice as large
void __cdecl playIntroVideo()
{
    unsigned long blitFlags;
    bool last = false;
    unsigned long frame = 0;

    surface_fillcolor(screenSurface, 0);   // 0x1005e1b0
    switch (pixelFormat) {   // 0x1005e198
    case PIXELFORMAT_565:
        blitFlags = introDoubleSize ? SMACKBUFFER565 | SMACKBLIT2X : SMACKBUFFER565 | SMACKBLIT1X;   // 0x10058930
        break;
    case PIXELFORMAT_555:
        blitFlags = introDoubleSize ? SMACKBUFFER555 | SMACKBLIT2X : SMACKBUFFER555 | SMACKBLIT1X;   // 0x10058930
        break;
    default:
        return;
    }
    cursorVisible = false;   // 0x1005e174
    gfx_update();
    SmackUseMMX(1);
    SmackSoundUseDirectSound(0);
    introVideo = SmackOpen("eqintro.smk", SMACKTRACKS | SMACKLOADEXTRA, SMACKAUTOEXTRA);   // 0x101c0d18
    if (introVideo == 0) {   // 0x101c0d18
        findCdDriveAndSetIntroPath();
        introVideo = SmackOpen(introPath, SMACKTRACKS | SMACKNOSKIP | SMACKLOADEXTRA, SMACKAUTOEXTRA);   // 0x101c0b18, 0x101c0d18
        if (introVideo == 0)   // 0x101c0d18
            return;
    }
    if (introVideo->Width > screenSurface->width || introVideo->Height > screenSurface->height) {   // 0x101c0d18, 0x1005e1b0
        SmackClose(introVideo);   // 0x101c0d18
        return;
    }
    void *picture = malloc(640 * 480);
    if (picture == 0) {
        SmackClose(introVideo);   // 0x101c0d18
        return;
    }
    if (introDoubleSize)   // 0x10058930
        SmackToBuffer(introVideo, 0, 0, introVideo->Width, introVideo->Height, picture, 0);   // 0x101c0d18
    else
        SmackToBuffer(introVideo, (640 - introVideo->Width) / 2, (480 - introVideo->Height) / 2, introVideo->Width,   // 0x101c0d18
            introVideo->Height, picture, 0);   // 0x101c0d18
    introBlitter = SmackBlitOpen(blitFlags);   // 0x101c0d1c
    if (introBlitter == 0) {   // 0x101c0d1c
        free(picture);
        SmackClose(introVideo);   // 0x101c0d18
        return;
    }
    do {
        drawNextVideoFrame(frontendWindow, picture);   // 0x101c06b4
        frame++;
        if (frame >= introVideo->Frames)   // 0x101c0d18
            last = true;
        if (intro_key_pressed())
            break;
        while (SmackWait(introVideo))   // 0x101c0d18
            ;
    } while (!last);
    free(picture);
    if (introBlitter) {   // 0x101c0d1c
        SmackBlitClose(introBlitter);   // 0x101c0d1c
        introBlitter = 0;   // 0x101c0d1c
    }
    if (introVideo) {   // 0x101c0d18
        SmackClose(introVideo);   // 0x101c0d18
        introVideo = 0;   // 0x101c0d18
    }
    cursorVisible = true;   // 0x1005e174
    event_clear(0);
}
