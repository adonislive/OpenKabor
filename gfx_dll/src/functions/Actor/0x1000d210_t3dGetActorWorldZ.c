/* 0x1000d210 t3dGetActorWorldZ: gives the z of the actor's place in the world, its height. */
#include "Actor.h"

float __cdecl t3dGetActorWorldZ(T3D_ACTORINSTANCE* actor)   /* 0x1000d210 */
{
    return actor->location.position.z;
}
