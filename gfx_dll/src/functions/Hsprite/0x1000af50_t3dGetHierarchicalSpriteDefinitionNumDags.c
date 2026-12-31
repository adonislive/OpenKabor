/* 0x1000af50 t3dGetHierarchicalSpriteDefinitionNumDags: how many parts (DAGs) a hierarchical sprite definition has.
   t3dGet3DSpriteCollisionVolume has the same code; the linker kept one copy. */
#include "Hsprite.h"

unsigned int __cdecl t3dGetHierarchicalSpriteDefinitionNumDags(HierarchicalSpriteDefinition* definition)   /* 0x1000af50 */
{
    return definition->numDags;
}
