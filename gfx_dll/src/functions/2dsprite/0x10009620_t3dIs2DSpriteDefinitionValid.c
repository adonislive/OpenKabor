/* 0x10009620 t3dIs2DSpriteDefinitionValid: 1 for a 2D sprite definition (type 9) with a default instance (type 0x0a), else 0, also for a
   null pointer. */
#include "2dsprite.h"

int __cdecl t3dIs2DSpriteDefinitionValid(Sprite2DDefinition* definition)   /* 0x10009620 */
{
    int result = 1;

    if (!definition || !definition->defaultInstance || definition->type != 9 || definition->defaultInstance->type != 0xa)
        result = 0;
    return result;
}
