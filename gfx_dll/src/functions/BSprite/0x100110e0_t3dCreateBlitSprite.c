/* 0x100110e0 t3dCreateBlitSprite: makes a blit sprite of a definition: a copy of its default instance, without a tag. The definition and
   the simple sprite have one user more. Never fails. */
#include "BSprite.h"

BlitSprite* __cdecl t3dCreateBlitSprite(T3D_WORLD* world, BlitSpriteDefinition* definition)   /* 0x100110e0 */
{
    BlitSprite* sprite;

    sprite = (BlitSprite*)t3dAllocateMemory(sizeof(BlitSprite));
    if (sprite) {
        *sprite = *definition->defaultInstance;
        sprite->tag = 0;
        sprite->flags = 0;
        sprite->shareCount = 0;
        if (_t3dAddItemToList(world, sprite)) {
            t3dFreeMemory(sprite);
            sprite = 0;
            goto done;
        }
        sprite->definition->shareCount++;
        sprite->simpleSprite->shareCount++;
    }
done:
    return sprite;
}
