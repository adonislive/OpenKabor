/* 0x10011d00 t3dGetHierarchicalSpriteDefinitionDefaultInstance: the default instance of a hierarchical sprite definition: the sprite
   that new ones are copied from. t3dGetCompositeSpriteUpdateInterval has the same code; the linker kept one copy. */
#include "Hsprite.h"

T3D_HIERARCHICALSPRITEINSTANCE* __cdecl t3dGetHierarchicalSpriteDefinitionDefaultInstance(HierarchicalSpriteDefinition* definition)   /* 0x10011d00 */
{
    return definition->defaultInstance;
}
