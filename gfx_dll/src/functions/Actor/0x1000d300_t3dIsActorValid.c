/* 0x1000d300 t3dIsActorValid: gives 0 when this is an actor by its type, -49858 when it is not. */
#include "Actor.h"

int __cdecl t3dIsActorValid(T3D_ACTORINSTANCE* actor)   /* 0x1000d300 */
{
    int result = 0;

    if (actor->type != 0x18)
        result = -49858;
    return result;
}
