/* 0x10064f70 t3dClearDevTextureCache: takes every texture off the device's list of textures on the card. Gives 0. Nothing in the DLL puts one
   on it (t3dReleaseCachedTexture 0x10064f30). */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

/* t3dReleaseCachedTexture, expanded here */
static __inline int release_cached_texture(T3D_tagBMINFO* texture)
{
    if (texture->bCached) {
        switch (_t3dgGlobals.device.type) {
        case T3D_DEVICE_D3D:
            t3dDetachBMInfoFromCachedChain(texture);
            if (texture->field_40)
                texture->field_40 = NULL;
            break;
        }
    }
    return 0;
}

extern "C" int t3dClearDevTextureCache(T3DDevice* device)
{
    while (device->firstTexture)
        release_cached_texture(device->firstTexture);
    device->firstTexture = NULL;
    device->lastTexture = NULL;
    return 0;
}
