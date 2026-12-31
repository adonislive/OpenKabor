/* 0x10014bb0 s3dGetDMSpriteCollisionVolume: the sprite's collision volume itself, not a copy. The DLL exports the same code as
   s3dIsDMRGBTrackDonePlaying, s3dIsDMTrackDonePlaying, t3dGet3DSpriteDefinition, t3dGet3DSpriteDefinitionDefaultInstance and
   t3dGetActorCollisionVolume too. */
#include "Dmsprite.h"

Volume* __cdecl s3dGetDMSpriteCollisionVolume(S3D_DMSPRITEINSTANCE* sprite)   /* 0x10014bb0 */
{
    return sprite->collisionVolume;
}
