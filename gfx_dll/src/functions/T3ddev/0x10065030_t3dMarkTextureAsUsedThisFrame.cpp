/* 0x10065030 t3dMarkTextureAsUsedThisFrame: puts a texture on the list of those used in this frame and adds its size in bytes to
   textureMemoryUsed; once in a frame, further calls do nothing. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" void t3dMarkTextureAsUsedThisFrame(T3D_tagBMINFO* texture)
{
    if (!texture->bUsed) {
        _t3dgGlobals.device.textureMemoryUsed += texture->imageDataSize;
        texture->bUsed = TRUE;
        texture->nextUsed = _t3dgGlobals.device.usedTextures;
        _t3dgGlobals.device.usedTextures = texture;
    }
}
