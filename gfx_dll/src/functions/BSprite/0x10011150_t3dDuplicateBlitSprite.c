/* 0x10011150 t3dDuplicateBlitSprite: makes a copy of a blit sprite, with its tint but without its tag. The definition and the simple
   sprite have one user more. Never fails. */
#include "BSprite.h"

BlitSprite* __cdecl t3dDuplicateBlitSprite(T3D_WORLD* world, BlitSprite* sprite)   /* 0x10011150 */
{
    BlitSprite* copy;

    copy = (BlitSprite*)t3dAllocateMemory(sizeof(BlitSprite));
    if (copy) {
        *copy = *sprite;
        copy->tag = 0;
        copy->flags = 0;
        copy->shareCount = 0;
        if (_t3dAddItemToList(world, copy)) {
            t3dFreeMemory(copy);
            copy = 0;
            goto done;
        }
        copy->definition->shareCount++;
        copy->simpleSprite->shareCount++;
    }
done:
    return copy;
}
