/* 0x10011e40 t3dGetCompositeSpriteCollisionVolumeType: the type of the collision volume of a composite sprite (Volume.h). The DLL exports
   the same code as t3dGet2DSpriteCollisionVolumeType, t3dGet3DSpriteCollisionVolumeType and
   t3dGetHierarchicalSpriteCollisionVolumeType. */
#include "Csprite.h"

int __cdecl t3dGetCompositeSpriteCollisionVolumeType(CompositeSprite* sprite)   /* 0x10011e40 */
{
    return sprite->collisionVolume->type;
}
