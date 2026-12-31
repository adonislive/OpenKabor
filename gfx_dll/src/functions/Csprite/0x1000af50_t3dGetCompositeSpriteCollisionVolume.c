/* 0x1000af50 t3dGetCompositeSpriteCollisionVolume: the collision volume of a composite sprite itself, not a copy.
   t3dGet3DSpriteCollisionVolume has the same code; the linker kept one copy. */
#include "Csprite.h"

Volume* __cdecl t3dGetCompositeSpriteCollisionVolume(CompositeSprite* sprite)   /* 0x1000af50 */
{
    return sprite->collisionVolume;
}
