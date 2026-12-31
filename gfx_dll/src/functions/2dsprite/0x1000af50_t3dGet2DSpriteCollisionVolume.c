/* 0x1000af50 t3dGet2DSpriteCollisionVolume: the collision volume of a 2D sprite itself, not a copy. t3dGet3DSpriteCollisionVolume has
   the same code; the linker kept one copy. */
#include "2dsprite.h"

Volume* __cdecl t3dGet2DSpriteCollisionVolume(Sprite2D* sprite)   /* 0x1000af50 */
{
    return sprite->collisionVolume;
}
