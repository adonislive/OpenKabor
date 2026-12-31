/* 0x1000d1b0 t3dGetActorCurrentAction: gives the number of the action the actor is in, from 0. */
#include "Actor.h"

unsigned int __cdecl t3dGetActorCurrentAction(T3D_ACTORINSTANCE* actor)   /* 0x1000d1b0 */
{
    return actor->currentAction;
}
