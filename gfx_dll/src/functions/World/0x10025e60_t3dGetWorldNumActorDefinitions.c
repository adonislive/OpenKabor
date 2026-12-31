/* 0x10025e60 t3dGetWorldNumActorDefinitions: how many actor definitions a world has. */
#include "World.h"

unsigned int __cdecl t3dGetWorldNumActorDefinitions(T3D_WORLD* world)   /* 0x10025e60 */
{
    return world->numActorDefinitions;
}
