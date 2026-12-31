/* 0x10014bc0 s3dSetDMSpriteCollisionVolume: gives the sprite a copy of the volume and frees its old one. Gives 0, or -49858 when no copy
   could be made; then the old one stays. */
#include "Dmsprite.h"

int __cdecl s3dSetDMSpriteCollisionVolume(T3D_WORLD* world, S3D_DMSPRITEINSTANCE* sprite, Volume* volume)   /* 0x10014bc0 */
{
    Volume* copy = t3dDuplicateVolume(world, volume);

    if (!copy)
        return -49858;
    t3dDestroyVolume(world, sprite->collisionVolume);
    sprite->collisionVolume = copy;
    return 0;
}
