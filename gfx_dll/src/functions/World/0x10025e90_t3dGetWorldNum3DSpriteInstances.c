/* 0x10025e90 t3dGetWorldNum3DSpriteInstances: how many 3D sprites a world has, with the one that each definition holds itself. */
#include "World.h"

unsigned int __cdecl t3dGetWorldNum3DSpriteInstances(T3D_WORLD* world)   /* 0x10025e90 */
{
    return world->num3DSpriteInstances;
}
