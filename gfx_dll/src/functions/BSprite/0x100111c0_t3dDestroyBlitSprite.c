/* 0x100111c0 t3dDestroyBlitSprite: frees a blit sprite when nothing uses it; its definition and its simple sprite have one user less.
   Gives 0, or -49851 while it is still used. */
#include "BSprite.h"

int __cdecl t3dDestroyBlitSprite(T3D_WORLD* world, BlitSprite* sprite)   /* 0x100111c0 */
{
    int result;

    if (sprite->shareCount)
        return -49851;
    sprite->definition->shareCount--;
    sprite->simpleSprite->shareCount--;
    if (sprite->flags & 1)
        t3dRemoveEntryFromDictionary(world, sprite->tag);
    result = _t3dRemoveItemFromList(world, sprite);
    if (sprite->tag)
        t3dFreeMemory(sprite->tag);
    t3dFreeMemory(sprite);
    return result;
}
