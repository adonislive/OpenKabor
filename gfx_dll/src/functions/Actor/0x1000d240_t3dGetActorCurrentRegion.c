/* 0x1000d240 t3dGetActorCurrentRegion: gives the region the actor's place is in (a T3D_REGION). */
#include "Actor.h"

void* __cdecl t3dGetActorCurrentRegion(T3D_WORLD* world, T3D_ACTORINSTANCE* actor)   /* 0x1000d240 */
{
    return world->regionList[actor->location.regionNumber];
}
