/* 0x10022900 t3dUndefineSimpleSprite: frees a definition and its default instance when nothing else uses them; each bitmap has one user
   less. Memory that the caller gave (flag 0x20) is not freed. Gives 0, or -49852 while one of the two is still used. */
#include "Ssprite.h"

int __cdecl t3dUndefineSimpleSprite(T3D_WORLD* world, SimpleSpriteDefinition* definition)   /* 0x10022900 */
{
    SimpleSprite* sprite;
    struct T3D_tagBMINFO*** bmInfo;
    int result;

    sprite = definition->defaultInstance;
    if (definition->shareCount != 1 || sprite->shareCount != 1)
        return -49852;
    if (sprite->flags & 1)
        t3dRemoveEntryFromDictionary(world, sprite->tag);
    _t3dRemoveItemFromList(world, sprite);
    if (sprite->tag)
        t3dFreeMemory(sprite->tag);
    if (definition->flags & 1)
        t3dRemoveEntryFromDictionary(world, definition->tag);
    result = _t3dRemoveItemFromList(world, definition);
    bmInfo = definition->bmInfoList + definition->numFrames;
    while (bmInfo-- > definition->bmInfoList)
        t3dUnshareObject((T3D_OBJECT*)**bmInfo);
    if (!(definition->flags & 0x20))
        t3dFreeMemory(definition);
    return result;
}
