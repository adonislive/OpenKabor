/* 0x10025e20 t3dGetWorldNum2DSpriteDefinitions: how many 2D sprite definitions a world has. */
#include "World.h"

unsigned int __cdecl t3dGetWorldNum2DSpriteDefinitions(T3D_WORLD* world)   /* 0x10025e20 */
{
    return world->num2DSpriteDefinitions;
}
