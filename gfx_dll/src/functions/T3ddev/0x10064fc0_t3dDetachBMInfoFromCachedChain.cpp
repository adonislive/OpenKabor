/* 0x10064fc0 t3dDetachBMInfoFromCachedChain (named as in the PPC client, removeRenderObjectFromList here before): unlinks a texture
   from the device's list of textures on the card; the ones before and after it are joined. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" void t3dDetachBMInfoFromCachedChain(T3D_tagBMINFO* texture)
{
    texture->bCached = FALSE;
    if (texture->previous) {
        texture->previous->next = texture->next;
    } else if (texture == _t3dgGlobals.device.firstTexture) {
        _t3dgGlobals.device.firstTexture = texture->next;
        if (texture->next)
            texture->next->previous = NULL;
    }
    if (texture->next) {
        texture->next->previous = texture->previous;
    } else if (texture == _t3dgGlobals.device.lastTexture) {
        _t3dgGlobals.device.lastTexture = texture->previous;
        if (texture->previous)
            texture->previous->next = NULL;
    }
    texture->next = NULL;
    texture->previous = NULL;
}
