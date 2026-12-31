/* 0x10025e80 t3dGetWorldNum2DSpriteInstances: how many 2D sprites a world has, with the one that each definition holds itself. */
#include "World.h"

unsigned int __cdecl t3dGetWorldNum2DSpriteInstances(T3D_WORLD* world)   /* 0x10025e80 */
{
    return world->num2DSpriteInstances;
}
