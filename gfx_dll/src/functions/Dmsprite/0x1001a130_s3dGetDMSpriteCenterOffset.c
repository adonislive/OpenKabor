/* 0x1001a130 s3dGetDMSpriteCenterOffset: copies the sprite's center offset to `offset`. Gives 0. t3dGetPointLightXYZ has the same code;
   the linker kept one copy. */
#include "Dmsprite.h"

int __cdecl s3dGetDMSpriteCenterOffset(S3D_DMSPRITEINSTANCE* sprite, T3D_XYZ* offset)   /* 0x1001a130 */
{
    *offset = sprite->centerOffset;
    return 0;
}
