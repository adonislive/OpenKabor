/* 0x1006b0d0 _t3dInvalidateFonts: before the device is reset: the fonts drawn from textures give up what it would lose. _t3dRestoreFonts
   0x1006b100 makes it again. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"
#include "d3dfont.h"

extern "C" void _t3dInvalidateFonts(void)
{
    int i;

    for (i = 0; i < 32; i++) {
        if (paActiveFonts[i] && !paActiveFonts[i]->bGDI)
            paActiveFonts[i]->d3dFont->InvalidateDeviceObjects();
    }
}
