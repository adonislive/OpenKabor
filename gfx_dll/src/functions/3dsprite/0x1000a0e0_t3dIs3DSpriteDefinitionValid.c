/* 0x1000a0e0 t3dIs3DSpriteDefinitionValid: 1 for a 3D sprite definition (type 0x0b) with a default instance (type 0x0c), else 0, also for a
   null pointer. */
#include "3dsprite.h"

int __cdecl t3dIs3DSpriteDefinitionValid(Sprite3DDefinition* definition)   /* 0x1000a0e0 */
{
    int result = 1;

    if (!definition || !definition->defaultInstance || definition->type != 0xb || definition->defaultInstance->type != 0xc)
        result = 0;
    return result;
}
