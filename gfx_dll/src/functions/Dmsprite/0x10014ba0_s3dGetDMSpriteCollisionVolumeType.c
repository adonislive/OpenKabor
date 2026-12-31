/* 0x10014ba0 s3dGetDMSpriteCollisionVolumeType: the type of the sprite's collision volume. The DLL exports the same code as
   t3dGetActorCollisionVolumeType too. */
#include "Dmsprite.h"

int __cdecl s3dGetDMSpriteCollisionVolumeType(S3D_DMSPRITEINSTANCE* sprite)   /* 0x10014ba0 */
{
    return sprite->collisionVolume->type;
}
