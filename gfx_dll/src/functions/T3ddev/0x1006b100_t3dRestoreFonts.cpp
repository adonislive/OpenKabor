/* 0x1006b100 _t3dRestoreFonts: after the device was reset: the fonts drawn from textures make again what _t3dInvalidateFonts 0x1006b0d0 gave
   up. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"
#include "d3dfont.h"

extern "C" void _t3dRestoreFonts(void)
{
    int i;

    for (i = 0; i < 32; i++) {
        if (paActiveFonts[i] && !paActiveFonts[i]->bGDI)
            paActiveFonts[i]->d3dFont->RestoreDeviceObjects();
    }
}
