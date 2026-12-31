/* 0x1006c6d0 t3dEnableAutoMipMapping: from now on textures are loaded with smaller copies for things far away (1), if the card can do that, or
   without (0). unused: every caller hands in a second value, which nothing here reads. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" void t3dEnableAutoMipMapping(int bEnable, int unused)
{
    if (bEnable == 1 && _t3dgGlobals.device.bMipMap)
        _t3dgGlobals.device.bAutoMipMap = 1;
    else
        _t3dgGlobals.device.bAutoMipMap = 0;
}
