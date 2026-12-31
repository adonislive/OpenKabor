/* 0x1000a700 t3dGet3DSpriteCenterOffset: copies the center offset of a 3D sprite to `offset`. Gives 0. */
#include "3dsprite.h"

int __cdecl t3dGet3DSpriteCenterOffset(Sprite3D* sprite, T3D_XYZ* offset)   /* 0x1000a700 */
{
    *offset = sprite->centerOffset;
    return 0;
}
