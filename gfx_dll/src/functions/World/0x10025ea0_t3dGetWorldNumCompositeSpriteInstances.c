/* 0x10025ea0 t3dGetWorldNumCompositeSpriteInstances: how many composite sprites a world has, with the one that each definition holds
   itself. */
#include "World.h"

unsigned int __cdecl t3dGetWorldNumCompositeSpriteInstances(T3D_WORLD* world)   /* 0x10025ea0 */
{
    return world->numCompositeSpriteInstances;
}
