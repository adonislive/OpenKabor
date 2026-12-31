/* 0x1000d200 t3dGetActorWorldY: gives the y of the actor's place in the world. */
#include "Actor.h"

float __cdecl t3dGetActorWorldY(T3D_ACTORINSTANCE* actor)   /* 0x1000d200 */
{
    return actor->location.position.y;
}
