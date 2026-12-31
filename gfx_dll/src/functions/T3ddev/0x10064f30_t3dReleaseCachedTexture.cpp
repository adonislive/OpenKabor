/* 0x10064f30 t3dReleaseCachedTexture: takes a texture off the device's list of textures on the card, when it is there (bCached). Nothing in the
   DLL puts one there, so this does nothing. Gives 0. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" int t3dReleaseCachedTexture(T3D_tagBMINFO* texture)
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
