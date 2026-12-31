/* 0x10011e40 t3dGetHierarchicalSpriteCollisionVolumeType: the type of the collision volume of a hierarchical sprite (Volume.h).
   t3dGetCompositeSpriteCollisionVolumeType has the same code; the linker kept one copy. */
#include "Hsprite.h"

int __cdecl t3dGetHierarchicalSpriteCollisionVolumeType(T3D_HIERARCHICALSPRITEINSTANCE* sprite)   /* 0x10011e40 */
{
    return sprite->collisionVolume->type;
}
