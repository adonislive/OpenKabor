/* 0x1000d870 t3dGetScaledActorBoundingRadius: gives the radius of the sphere round the actor in the world: its bounding radius times its scale. */
#include "Actor.h"

float __cdecl t3dGetScaledActorBoundingRadius(T3D_ACTORINSTANCE* actor)   /* 0x1000d870 */
{
    return actor->boundingRadius * actor->scaleFactor;
}
