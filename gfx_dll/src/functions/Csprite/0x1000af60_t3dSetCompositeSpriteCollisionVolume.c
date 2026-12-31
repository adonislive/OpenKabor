/* 0x1000af60 t3dSetCompositeSpriteCollisionVolume: gives a composite sprite a copy of a volume as its collision volume and frees the old
   one. Gives 0, or -49855 for a volume of an unknown type, of which no copy is made; then the old one stays.
   t3dSet3DSpriteCollisionVolume has the same code; the linker kept one copy. */
#include "Csprite.h"

int __cdecl t3dSetCompositeSpriteCollisionVolume(T3D_WORLD* world, CompositeSprite* sprite, Volume* volume)   /* 0x1000af60 */
{
    Volume* copy;

    copy = t3dDuplicateVolume(world, volume);
    if (!copy)
        return -49855;
    t3dDestroyVolume(world, sprite->collisionVolume);
    sprite->collisionVolume = copy;
    return 0;
}
