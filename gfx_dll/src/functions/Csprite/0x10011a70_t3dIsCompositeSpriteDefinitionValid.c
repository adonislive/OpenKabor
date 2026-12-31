/* 0x10011a70 t3dIsCompositeSpriteDefinitionValid: 1 for a composite sprite definition (type 0x11) with a default instance (type 0x12),
   else 0, also for a null pointer. */
#include "Csprite.h"

int __cdecl t3dIsCompositeSpriteDefinitionValid(CompositeSpriteDefinition* definition)   /* 0x10011a70 */
{
    int result = 1;

    if (!definition || !definition->defaultInstance || definition->type != 0x11 || definition->defaultInstance->type != 0x12)
        result = 0;
    return result;
}
