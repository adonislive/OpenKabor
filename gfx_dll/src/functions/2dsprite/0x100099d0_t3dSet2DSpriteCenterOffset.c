/* 0x100099d0 t3dSet2DSpriteCenterOffset: sets the center offset of a 2D sprite: how far its middle is from the place of its actor. Gives
   0. */
#include "2dsprite.h"

int __cdecl t3dSet2DSpriteCenterOffset(Sprite2D* sprite, T3D_XYZ* offset)   /* 0x100099d0 */
{
    sprite->centerOffset = *offset;
    return 0;
}
