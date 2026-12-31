/* 0x10025d40 t3dSetWorldTime: sets a world's time now, in milliseconds. Gives 0. */
#include "World.h"

int __cdecl t3dSetWorldTime(T3D_WORLD* world, unsigned int time)   /* 0x10025d40 */
{
    world->time = time;
    return 0;
}
