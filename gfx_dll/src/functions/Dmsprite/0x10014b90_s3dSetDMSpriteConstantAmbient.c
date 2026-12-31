/* 0x10014b90 s3dSetDMSpriteConstantAmbient: sets the sprite's constant ambient color. Gives 0. */
#include "Dmsprite.h"

int __cdecl s3dSetDMSpriteConstantAmbient(S3D_DMSPRITEINSTANCE* sprite, T3D_RGB* color)   /* 0x10014b90 */
{
    sprite->constantAmbient = *color;
    return 0;
}
