/* 0x1006a580 t3dOverlayOpen: makes an overlay out of a texture. One that came from a pack file is used up: the overlay takes its pictures
   over and the rest is freed. Any other stays, is remembered in source, and is given up with the overlay. Gives the overlay. The NULL for
   no memory never comes: t3dAllocateMemory 0x10081140 ends the program instead. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" T3D_OVERLAY* t3dOverlayOpen(void* world, T3D_tagBMINFO* texture, int flags)
{
    T3D_OVERLAY* overlay;

    overlay = (T3D_OVERLAY*)t3dAllocateMemory(sizeof(T3D_OVERLAY));
    if (overlay) {
        if (_t3dgGlobals.device.caps.MaxTextureWidth >= texture->width && _t3dgGlobals.device.caps.MaxTextureHeight >= texture->height) {
            overlay->width = texture->textureWidth;
            overlay->height = texture->textureHeight;
        } else {
            overlay->width = texture->width;
            overlay->height = texture->height;
        }
        overlay->flags = flags;
        overlay->texture = texture->texture;
        overlay->textures = texture->textures;
        if (!texture->packFile) {
            overlay->source = texture;
            texture->flags |= 0x10;
        } else {
            overlay->source = NULL;
            texture->texture = NULL;
            texture->textures = NULL;
            t3dUndefineBMInfo(world, &texture);
        }
    }
    return overlay;
}
