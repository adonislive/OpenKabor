/* 0x1000af50 t3dGet3DSpriteCollisionVolume: the collision volume of a 3D sprite itself, not a copy. The DLL exports the same code under
   nineteen other names, which read the field at 0x14 of their own types. */
#include "3dsprite.h"

Volume* __cdecl t3dGet3DSpriteCollisionVolume(Sprite3D* sprite)   /* 0x1000af50 */
{
    return sprite->collisionVolume;
}
