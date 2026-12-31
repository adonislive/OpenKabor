/* 0x10014bb0 t3dGet3DSpriteDefinitionDefaultInstance: the default instance of a 3D sprite definition: the sprite that new ones are copied from.
   s3dGetDMSpriteCollisionVolume has the same code; the linker kept one copy. */
#include "3dsprite.h"

Sprite3D* __cdecl t3dGet3DSpriteDefinitionDefaultInstance(Sprite3DDefinition* definition)   /* 0x10014bb0 */
{
    return definition->defaultInstance;
}
