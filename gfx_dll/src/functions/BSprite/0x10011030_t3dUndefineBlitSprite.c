/* 0x10011030 t3dUndefineBlitSprite: frees a definition and its default instance when nothing else uses them; the simple sprite has one
   user less. Gives 0, or -49852 while one of the two is still used. */
#include "BSprite.h"

int __cdecl t3dUndefineBlitSprite(T3D_WORLD* world, BlitSpriteDefinition* definition)   /* 0x10011030 */
{
    BlitSprite* sprite = definition->defaultInstance;

    if (definition->shareCount != 1 || sprite->shareCount != 1)
        return -49852;
    sprite->simpleSprite->shareCount--;
    if (sprite->flags & 1)
        t3dRemoveEntryFromDictionary(world, sprite->tag);
    _t3dRemoveItemFromList(world, sprite);
    if (sprite->tag)
        t3dFreeMemory(sprite->tag);
    t3dFreeMemory(sprite);
    if (definition->flags & 1)
        t3dRemoveEntryFromDictionary(world, definition->tag);
    _t3dRemoveItemFromList(world, definition);
    if (definition->tag)
        t3dFreeMemory(definition->tag);
    t3dFreeMemory(definition);
    return 0;
}
