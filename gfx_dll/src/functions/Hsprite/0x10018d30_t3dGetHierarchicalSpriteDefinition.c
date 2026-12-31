/* 0x10018d30 t3dGetHierarchicalSpriteDefinition: the definition that a hierarchical sprite was made of. */
#include "Hsprite.h"

HierarchicalSpriteDefinition* __cdecl t3dGetHierarchicalSpriteDefinition(T3D_HIERARCHICALSPRITEINSTANCE* sprite)   /* 0x10018d30 */
{
    return sprite->definition;
}
