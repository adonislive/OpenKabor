/* 0x10025e10 t3dGetWorldNumSimpleSpriteDefinitions: how many simple sprite definitions a world has. */
#include "World.h"

unsigned int __cdecl t3dGetWorldNumSimpleSpriteDefinitions(T3D_WORLD* world)   /* 0x10025e10 */
{
    return world->numSimpleSpriteDefinitions;
}
