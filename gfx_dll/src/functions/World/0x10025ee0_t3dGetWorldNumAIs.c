/* 0x10025ee0 t3dGetWorldNumAIs: how many AIs a world has. */
#include "World.h"

unsigned int __cdecl t3dGetWorldNumAIs(T3D_WORLD* world)   /* 0x10025ee0 */
{
    return world->numAIs;
}
