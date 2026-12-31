/* 0x10014bb0 t3dGet3DSpriteDefinition: the definition that a 3D sprite was made of. s3dGetDMSpriteCollisionVolume has the same code; the linker
   kept one copy. */
#include "3dsprite.h"

Sprite3DDefinition* __cdecl t3dGet3DSpriteDefinition(Sprite3D* sprite)   /* 0x10014bb0 */
{
    return sprite->definition;
}
