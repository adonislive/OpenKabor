/* 0x10019040 t3dGetWorldTime: a world's time now, in milliseconds (the game sets it). t3dGetDagSprite has the same code; the linker
   kept one copy. */
#include "World.h"

unsigned int __cdecl t3dGetWorldTime(T3D_WORLD* world)   /* 0x10019040 */
{
    return world->time;
}
