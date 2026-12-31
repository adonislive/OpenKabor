/* 0x10064f60 t3dInitDevTextureCacheLinks: the device's list of textures on the card starts empty. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" void t3dInitDevTextureCacheLinks(void)
{
    _t3dgGlobals.device.firstTexture = NULL;
    _t3dgGlobals.device.lastTexture = NULL;
}
