/* 0x10014bb0 t3dGetActorCollisionVolume: gives the actor's collision volume. s3dGetDMSpriteCollisionVolume has the same code; the linker kept
   one copy. */
#include "Actor.h"

Volume* __cdecl t3dGetActorCollisionVolume(T3D_ACTORINSTANCE* actor)   /* 0x10014bb0 */
{
    return actor->collisionVolume;
}
