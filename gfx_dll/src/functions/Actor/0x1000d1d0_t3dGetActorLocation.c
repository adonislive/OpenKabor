/* 0x1000d1d0 t3dGetActorLocation: copies the actor's place, its angles and the number of its region to location. Gives 0. */
#include "Actor.h"

int __cdecl t3dGetActorLocation(T3D_ACTORINSTANCE* actor, T3D_LOCATION* location)   /* 0x1000d1d0 */
{
    *location = actor->location;
    return 0;
}
