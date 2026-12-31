/* 0x1000d860 t3dGetActorBoundingRadius: gives the radius of the sphere round the actor, before its scale. */
#include "Actor.h"

float __cdecl t3dGetActorBoundingRadius(T3D_ACTORINSTANCE* actor)   /* 0x1000d860 */
{
    return actor->boundingRadius;
}
