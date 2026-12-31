/* 0x10025ec0 t3dGetWorldNumActorInstances: how many actors a world has, without the one that each definition holds itself. */
#include "World.h"

unsigned int __cdecl t3dGetWorldNumActorInstances(T3D_WORLD* world)   /* 0x10025ec0 */
{
    if (world->numActorInstances > world->numActorDefinitions)
        return world->numActorInstances - world->numActorDefinitions;
    return 0;
}
