/* 0x10025eb0 t3dGetWorldNumHierarchicalSpriteInstances: how many hierarchical sprites a world has, with the one that each definition
   holds itself. */
#include "World.h"

unsigned int __cdecl t3dGetWorldNumHierarchicalSpriteInstances(T3D_WORLD* world)   /* 0x10025eb0 */
{
    return world->numHierarchicalSpriteInstances;
}
