/* 0x1000d230 t3dGetActorRoll: gives how far the actor leans to its side; 512 to the circle. */
#include "Actor.h"

float __cdecl t3dGetActorRoll(T3D_ACTORINSTANCE* actor)   /* 0x1000d230 */
{
    return actor->location.roll;
}
