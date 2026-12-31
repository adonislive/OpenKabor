/* 0x1000d8d0 t3dGetActorScaleFactor: gives the actor's scale; 1 is the size its sprites have. */
#include "Actor.h"

float __cdecl t3dGetActorScaleFactor(T3D_ACTORINSTANCE* actor)   /* 0x1000d8d0 */
{
    return actor->scaleFactor;
}
