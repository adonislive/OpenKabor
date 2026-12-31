/* 0x1000af50 t3dGetHierarchicalSpriteCollisionVolume: the collision volume of a hierarchical sprite itself, not a copy.
   t3dGet3DSpriteCollisionVolume has the same code; the linker kept one copy. */
#include "Hsprite.h"

Volume* __cdecl t3dGetHierarchicalSpriteCollisionVolume(T3D_HIERARCHICALSPRITEINSTANCE* sprite)   /* 0x1000af50 */
{
    return sprite->collisionVolume;
}
