/* 0x10014ba0 t3dGetActorCollisionVolumeType: gives the type of the actor's collision volume, which it must have.
   s3dGetDMSpriteCollisionVolumeType has the same code; the linker kept one copy. */
#include "Actor.h"

int __cdecl t3dGetActorCollisionVolumeType(T3D_ACTORINSTANCE* actor)   /* 0x10014ba0 */
{
    return actor->collisionVolume->type;
}
