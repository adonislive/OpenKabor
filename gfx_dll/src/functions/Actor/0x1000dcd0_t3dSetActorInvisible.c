/* 0x1000dcd0 t3dSetActorInvisible: 1: the actor is not drawn, 0: it is drawn again. Gives 0. */
#include "Actor.h"

int __cdecl t3dSetActorInvisible(T3D_ACTORINSTANCE* actor, int invisible)   /* 0x1000dcd0 */
{
    if (invisible)
        actor->flags |= 0x40000000;
    else
        actor->flags &= ~0x40000000;
    return 0;
}
