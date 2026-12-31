/* 0x1000a720 t3dSet3DSpriteCenterOffset: sets the center offset of a 3D sprite: how far its middle is from the place of its actor. Gives 0. */
#include "3dsprite.h"

int __cdecl t3dSet3DSpriteCenterOffset(Sprite3D* sprite, T3D_XYZ* offset)   /* 0x1000a720 */
{
    sprite->centerOffset = *offset;
    return 0;
}
