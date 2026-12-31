/* 0x10025f30 t3dGetWorldNumZones: how many zones a world has. */
#include "World.h"

unsigned int __cdecl t3dGetWorldNumZones(T3D_WORLD* world)   /* 0x10025f30 */
{
    return world->numZones;
}
