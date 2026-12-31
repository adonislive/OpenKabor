/* 0x10011e40 t3dGet3DSpriteCollisionVolumeType: the type of the collision volume of a 3D sprite (Volume.h).
   t3dGetCompositeSpriteCollisionVolumeType has the same code; the linker kept one copy. */
#include "3dsprite.h"

int __cdecl t3dGet3DSpriteCollisionVolumeType(Sprite3D* sprite)   /* 0x10011e40 */
{
    return sprite->collisionVolume->type;
}
