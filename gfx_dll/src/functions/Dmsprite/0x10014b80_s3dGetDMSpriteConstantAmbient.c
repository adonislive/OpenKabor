/* 0x10014b80 s3dGetDMSpriteConstantAmbient: copies the sprite's constant ambient color to `color`. Gives 0. */
#include "Dmsprite.h"

int __cdecl s3dGetDMSpriteConstantAmbient(S3D_DMSPRITEINSTANCE* sprite, T3D_RGB* color)   /* 0x10014b80 */
{
    *color = sprite->constantAmbient;
    return 0;
}
