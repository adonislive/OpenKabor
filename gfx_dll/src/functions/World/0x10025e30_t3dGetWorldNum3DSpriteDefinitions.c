/* 0x10025e30 t3dGetWorldNum3DSpriteDefinitions: how many 3D sprite definitions a world has. */
#include "World.h"

unsigned int __cdecl t3dGetWorldNum3DSpriteDefinitions(T3D_WORLD* world)   /* 0x10025e30 */
{
    return world->num3DSpriteDefinitions;
}
