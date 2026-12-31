/* 0x1000d220 t3dGetActorHeading: gives the way the actor faces; 512 to the circle. */
#include "Actor.h"

float __cdecl t3dGetActorHeading(T3D_ACTORINSTANCE* actor)   /* 0x1000d220 */
{
    return actor->location.heading;
}
