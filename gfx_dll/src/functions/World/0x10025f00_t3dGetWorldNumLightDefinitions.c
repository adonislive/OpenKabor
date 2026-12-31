/* 0x10025f00 t3dGetWorldNumLightDefinitions: how many light definitions a world has. */
#include "World.h"

unsigned int __cdecl t3dGetWorldNumLightDefinitions(T3D_WORLD* world)   /* 0x10025f00 */
{
    return world->numLightDefinitions;
}
