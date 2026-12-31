/* 0x100099b0 t3dGet2DSpriteCenterOffset: copies the center offset of a 2D sprite to `offset`. Gives 0. */
#include "2dsprite.h"

int __cdecl t3dGet2DSpriteCenterOffset(Sprite2D* sprite, T3D_XYZ* offset)   /* 0x100099b0 */
{
    *offset = sprite->centerOffset;
    return 0;
}
