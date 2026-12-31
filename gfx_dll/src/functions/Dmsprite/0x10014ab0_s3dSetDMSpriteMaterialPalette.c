/* 0x10014ab0 s3dSetDMSpriteMaterialPalette: gives a sprite another material palette (0: none). The old one has one user less, the new
   one one more; neither is freed. Gives 0. */
#include "Dmsprite.h"

int __cdecl s3dSetDMSpriteMaterialPalette(S3D_DMSPRITEINSTANCE* sprite, struct S3D_MATERIALPALETTE* palette)   /* 0x10014ab0 */
{
    if (sprite->materialPalette)
        t3dUnshareObject(sprite->materialPalette);
    sprite->materialPalette = palette;
    if (palette)
        t3dShareObject(palette);
    return 0;
}
