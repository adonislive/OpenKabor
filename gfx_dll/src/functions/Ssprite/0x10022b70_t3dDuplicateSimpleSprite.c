/* 0x10022b70 t3dDuplicateSimpleSprite: makes a copy of a simple sprite, which shows the same frame, but has no tag and is not suspended.
   Its next frame is due one update interval from now, and the definition has one user more. Never fails. */
#include "Ssprite.h"

SimpleSprite* __cdecl t3dDuplicateSimpleSprite(T3D_WORLD* world, SimpleSprite* from)   /* 0x10022b70 */
{
    SimpleSprite* sprite;

    sprite = (SimpleSprite*)t3dAllocateMemory(sizeof(SimpleSprite));
    if (sprite) {
        *sprite = *from;
        sprite->tag = 0;
        sprite->flags = 0;
        sprite->shareCount = 0;
        sprite->nextUpdateTime = sprite->updateInterval + world->time;
        if (_t3dAddItemToList(world, sprite)) {
            t3dFreeMemory(sprite);
            sprite = 0;
            goto done;
        }
        sprite->definition->shareCount++;
    }
done:
    return sprite;
}
