/* 0x10025f40 t3dGetWorldNumActiveAIs: how many AIs that are called at intervals a world has. */
#include "World.h"

unsigned int __cdecl t3dGetWorldNumActiveAIs(T3D_WORLD* world)   /* 0x10025f40 */
{
    return world->numActiveAIs;
}
