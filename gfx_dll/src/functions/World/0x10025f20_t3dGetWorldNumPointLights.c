/* 0x10025f20 t3dGetWorldNumPointLights: how many point lights a world has. */
#include "World.h"

unsigned int __cdecl t3dGetWorldNumPointLights(T3D_WORLD* world)   /* 0x10025f20 */
{
    return world->numPointLights;
}
