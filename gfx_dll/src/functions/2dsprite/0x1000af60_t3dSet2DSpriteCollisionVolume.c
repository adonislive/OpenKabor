/* 0x1000af60 t3dSet2DSpriteCollisionVolume: gives a 2D sprite a copy of a volume as its collision volume and frees the old one. Gives 0,
   or -49855 for a volume of an unknown type, of which no copy is made; then the old one stays. t3dSet3DSpriteCollisionVolume has the same
   code; the linker kept one copy. */
#include "2dsprite.h"

int __cdecl t3dSet2DSpriteCollisionVolume(T3D_WORLD* world, Sprite2D* sprite, Volume* volume)   /* 0x1000af60 */
{
    Volume* copy;

    copy = t3dDuplicateVolume(world, volume);
    if (!copy)
        return -49855;
    t3dDestroyVolume(world, sprite->collisionVolume);
    sprite->collisionVolume = copy;
    return 0;
}
