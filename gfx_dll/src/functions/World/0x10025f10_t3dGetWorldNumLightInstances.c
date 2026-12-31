/* 0x10025f10 t3dGetWorldNumLightInstances: how many lights a world has, with the one that each definition holds itself. */
#include "World.h"

unsigned int __cdecl t3dGetWorldNumLightInstances(T3D_WORLD* world)   /* 0x10025f10 */
{
    return world->numLightInstances;
}
