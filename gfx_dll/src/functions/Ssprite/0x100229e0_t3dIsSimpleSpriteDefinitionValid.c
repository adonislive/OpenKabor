/* 0x100229e0 t3dIsSimpleSpriteDefinitionValid: 1 for a simple sprite definition (type 5) with a default instance (type 6), else 0, also
   for a null pointer. */
#include "Ssprite.h"

int __cdecl t3dIsSimpleSpriteDefinitionValid(SimpleSpriteDefinition* definition)   /* 0x100229e0 */
{
    int result = 1;

    if (!definition || !definition->defaultInstance || definition->type != 5 || definition->defaultInstance->type != 6)
        result = 0;
    return result;
}
