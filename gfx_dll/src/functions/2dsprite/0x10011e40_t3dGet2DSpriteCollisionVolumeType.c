/* 0x10011e40 t3dGet2DSpriteCollisionVolumeType: the type of the collision volume of a 2D sprite (Volume.h).
   t3dGetCompositeSpriteCollisionVolumeType has the same code; the linker kept one copy. */
#include "2dsprite.h"

int __cdecl t3dGet2DSpriteCollisionVolumeType(Sprite2D* sprite)   /* 0x10011e40 */
{
    return sprite->collisionVolume->type;
}
