/* 0x1000af60 t3dSet3DSpriteCollisionVolume: gives a 3D sprite a copy of a volume as its collision volume and frees the old one. Gives 0, or
   -49855 for a volume of an unknown type, of which no copy is made; then the old one stays. The DLL exports the same code as
   t3dSet2DSpriteCollisionVolume and t3dSetCompositeSpriteCollisionVolume. */
#include "3dsprite.h"

int __cdecl t3dSet3DSpriteCollisionVolume(T3D_WORLD* world, Sprite3D* sprite, Volume* volume)   /* 0x1000af60 */
{
    Volume* copy;

    copy = t3dDuplicateVolume(world, volume);
    if (!copy)
        return -49855;
    t3dDestroyVolume(world, sprite->collisionVolume);
    sprite->collisionVolume = copy;
    return 0;
}
