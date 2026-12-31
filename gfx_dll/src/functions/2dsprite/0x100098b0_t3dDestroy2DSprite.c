/* 0x100098b0 t3dDestroy2DSprite: frees a 2D sprite when nothing uses it, and its collision volume; its definition has one user less.
   Gives 0, or -49851 while it is still used. */
#include "2dsprite.h"

int __cdecl t3dDestroy2DSprite(T3D_WORLD* world, Sprite2D* sprite)   /* 0x100098b0 */
{
    int result;

    if (sprite->shareCount)
        return -49851;
    sprite->definition->shareCount--;
    t3dDestroyVolume(world, sprite->collisionVolume);
    if (sprite->flags & 1)
        t3dRemoveEntryFromDictionary(world, sprite->tag);
    result = _t3dRemoveItemFromList(world, sprite);
    if (sprite->tag)
        t3dFreeMemory(sprite->tag);
    t3dFreeMemory(sprite);
    return result;
}
