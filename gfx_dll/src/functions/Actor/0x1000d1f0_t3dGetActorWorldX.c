/* 0x1000d1f0 t3dGetActorWorldX: gives the x of the actor's place in the world. */
#include "Actor.h"

float __cdecl t3dGetActorWorldX(T3D_ACTORINSTANCE* actor)   /* 0x1000d1f0 */
{
    return actor->location.position.x;
}
