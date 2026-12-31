/* 0x10019200 t3dSetHierarchicalSpriteDefinitionBoundingRadius: sets the bounding radius of a hierarchical sprite definition. */
#include "Hsprite.h"

void __cdecl t3dSetHierarchicalSpriteDefinitionBoundingRadius(HierarchicalSpriteDefinition* definition, float radius)   /* 0x10019200 */
{
    definition->boundingRadius = radius;
}
