/* 0x10021700 s3dSetStringSpriteTint: sets the color of the text (at first 255, 255, 255: white); the light it stands in changes that
   (s3dPaintStringSprite 0x10054820). Always 0. */
// COMPILE_FLAGS: /O2
#include "S3dfontt.h"

extern "C" int s3dSetStringSpriteTint(S3D_STRINGSPRITE* sprite, T3D_RGB* tint)   /* 0x10021700 */
{
    sprite->tint = *tint;
    return 0;
}
