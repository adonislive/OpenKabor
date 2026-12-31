/* 0x10018c90 t3dIsHierarchicalSpriteDefinitionValid: 1 for a hierarchical sprite definition (type 0x13) with a default instance (type
   0x14), else 0, also for a null pointer. */
#include "Hsprite.h"

int __cdecl t3dIsHierarchicalSpriteDefinitionValid(HierarchicalSpriteDefinition* definition)   /* 0x10018c90 */
{
    if (!definition)
        return 0;
    if (!definition->defaultInstance)
        return 0;
    if (definition->type != 0x13)
        return 0;
    return definition->defaultInstance->type == 0x14;
}
