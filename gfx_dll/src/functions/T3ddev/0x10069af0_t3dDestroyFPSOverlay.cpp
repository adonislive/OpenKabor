/* 0x10069af0 t3dDestroyFPSOverlay: gives up the font of t3dDoFPSOverlay 0x10069b70, if there is one. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"
#include "d3dfont.h"

extern "C" void t3dDestroyFPSOverlay(void)
{
    if (pFPSOverlay) {
        T3D_FONT* font = pFPSOverlay;

        DESTROY_FONT(font)
        pFPSOverlay = NULL;
    }
}
