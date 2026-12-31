/* 0x10025e70 t3dGetWorldNumSimpleSpriteInstances: how many simple sprites a world has, with the one that each definition holds itself. */
#include "World.h"

unsigned int __cdecl t3dGetWorldNumSimpleSpriteInstances(T3D_WORLD* world)   /* 0x10025e70 */
{
    return world->numSimpleSpriteInstances;
}
