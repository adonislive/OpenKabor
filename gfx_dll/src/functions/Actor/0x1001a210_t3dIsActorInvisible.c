/* 0x1001a210 t3dIsActorInvisible: gives 1 when the actor is not drawn (t3dSetActorInvisible 0x1000dcd0), else 0. t3dPointLightHasStaticInfluence
   has the same code; the linker kept one copy. */
#include "Actor.h"

int __cdecl t3dIsActorInvisible(T3D_ACTORINSTANCE* actor)   /* 0x1001a210 */
{
    return (actor->flags & 0x40000000) != 0;
}
