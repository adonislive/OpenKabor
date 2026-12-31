/* 0x10025e40 t3dGetWorldNumCompositeSpriteDefinitions: how many composite sprite definitions a world has. */
#include "World.h"

unsigned int __cdecl t3dGetWorldNumCompositeSpriteDefinitions(T3D_WORLD* world)   /* 0x10025e40 */
{
    return world->numCompositeSpriteDefinitions;
}
