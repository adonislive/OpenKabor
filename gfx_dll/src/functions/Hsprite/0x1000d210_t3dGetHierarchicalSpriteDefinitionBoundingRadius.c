/* 0x1000d210 t3dGetHierarchicalSpriteDefinitionBoundingRadius: the bounding radius of a hierarchical sprite definition; an actor's scale
   is not in it. t3dGetActorWorldZ has the same code; the linker kept one copy. */
#include "Hsprite.h"

float __cdecl t3dGetHierarchicalSpriteDefinitionBoundingRadius(HierarchicalSpriteDefinition* definition)   /* 0x1000d210 */
{
    return definition->boundingRadius;
}
