/* 0x10022a60 t3dCreateSimpleSprite: makes a simple sprite of a definition: a copy of its default instance, in the memory given or in new
   memory of s3dCalcSimpleSpriteAllocSize 0x10022a40 bytes. Its next frame is due one update interval from now, and the definition has
   one user more. With a tag it goes into the world's dictionary, but stays out when the tag is in use already. The 0s never come:
   t3dAllocateMemory 0x10081140 ends the program without memory, and _t3dAddItemToList 0x1001b540 refuses no simple sprite (if it did,
   the memory would be freed even when it is the caller's). */
#include "Ssprite.h"

SimpleSprite* __cdecl t3dCreateSimpleSprite(T3D_WORLD* world, void* memory, const char* tag, SimpleSpriteDefinition* definition)   /* 0x10022a60 */
{
    SimpleSprite* sprite;

    if (memory) {
        sprite = (SimpleSprite*)memory;
    } else {
        unsigned int size = sizeof(SimpleSprite);

        if (tag)
            size += strlen(tag) + 1;
        sprite = (SimpleSprite*)t3dAllocateMemory(size);
        if (!sprite)
            goto failed;
    }
    *sprite = *definition->defaultInstance;
    sprite->tag = 0;
    sprite->flags = 0;
    sprite->shareCount = 0;
    sprite->nextUpdateTime = sprite->updateInterval + world->time;
    if (memory)
        sprite->flags |= 0x20;
    if (tag) {
        sprite->tag = (char*)(sprite + 1);
        strcpy(sprite->tag, tag);
    } else {
        sprite->tag = 0;
    }
    if (_t3dAddItemToList(world, sprite)) {
        t3dFreeMemory(sprite);
        sprite = 0;
        goto done;
    }
    if (tag && t3dAddEntryToDictionary(world, sprite) < 0) {
        _t3dRemoveItemFromList(world, sprite);
        goto failed;
    }
    definition->shareCount++;
done:
    return sprite;

failed:
    if (sprite && !memory)
        t3dFreeMemory(sprite);
    return 0;
}
