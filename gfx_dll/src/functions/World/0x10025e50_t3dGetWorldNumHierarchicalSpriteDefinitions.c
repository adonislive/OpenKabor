/* 0x10025e50 t3dGetWorldNumHierarchicalSpriteDefinitions: how many hierarchical sprite definitions a world has. */
#include "World.h"

unsigned int __cdecl t3dGetWorldNumHierarchicalSpriteDefinitions(T3D_WORLD* world)   /* 0x10025e50 */
{
    return world->numHierarchicalSpriteDefinitions;
}
