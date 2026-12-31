/* 0x10014b60 s3dSetDMSpriteCenterOffset: sets what is added to each point of the sprite's mesh before it is turned and put in its place.
   Gives 0. */
#include "Dmsprite.h"

int __cdecl s3dSetDMSpriteCenterOffset(S3D_DMSPRITEINSTANCE* sprite, T3D_XYZ* offset)   /* 0x10014b60 */
{
    sprite->centerOffset = *offset;
    return 0;
}
