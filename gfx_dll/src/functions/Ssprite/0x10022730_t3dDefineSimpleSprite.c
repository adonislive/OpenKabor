/* 0x10022730 t3dDefineSimpleSprite: makes a simple sprite definition and its default instance in one piece of memory (the one given, or
   a new one of s3dCalcSimpleSpriteDefAllocSize 0x10022700 bytes). It copies the list of frames, and each bitmap has one user more. When
   a simple sprite definition has the tag already, that one is given back as it is. Gives 0 only when something else has the tag. The
   DLL's own mistake: the code provides for tag being 0, but looks it up first, which crashes then. If the default instance could not be
   put into the world's list, a definition that is in no list would be given back; _t3dAddItemToList 0x1001b540 never refuses it, so that
   doesn't happen. */
#include "Ssprite.h"

SimpleSpriteDefinition* __cdecl t3dDefineSimpleSprite(T3D_WORLD* world, void* memory, const char* tag, unsigned int numFrames,
    struct T3D_tagBMINFO*** bmInfoList, unsigned int currentFrame, int updateInterval, int skipFrames)   /* 0x10022730 */
{
    SimpleSpriteDefinition* definition;
    SimpleSprite* sprite;
    struct T3D_tagBMINFO*** bmInfo;
    char* p;

    definition = (SimpleSpriteDefinition*)t3dGetPointerFromDictionary(world, tag);
    if (definition) {
        if (definition->type != 5)
            definition = 0;
        goto done;
    }
    if (memory) {
        definition = (SimpleSpriteDefinition*)memory;
    } else {
        unsigned int size = sizeof(SimpleSpriteDefinition) + numFrames * sizeof(struct T3D_tagBMINFO**) + sizeof(SimpleSprite);

        if (tag)
            size += strlen(tag) + 1;
        definition = (SimpleSpriteDefinition*)t3dAllocateMemory(size);
        if (!definition)
            goto failed;
    }
    definition->type = 5;
    definition->flags = 0;
    definition->shareCount = 1;
    definition->numFrames = numFrames;
    if (memory)
        definition->flags |= 0x20;
    p = (char*)(definition + 1);
    if (tag) {
        definition->tag = p;
        p += strlen(tag) + 1;
        strcpy(definition->tag, tag);
    } else {
        definition->tag = 0;
    }
    definition->bmInfoList = (struct T3D_tagBMINFO***)p;
    p += numFrames * sizeof(struct T3D_tagBMINFO**);
    memcpy(definition->bmInfoList, bmInfoList, numFrames * sizeof(struct T3D_tagBMINFO**));
    if (_t3dAddItemToList(world, definition))
        goto failed;
    if (t3dAddEntryToDictionary(world, definition) < 0) {
        _t3dRemoveItemFromList(world, definition);
        goto failed;
    }
    sprite = (SimpleSprite*)p;
    definition->defaultInstance = sprite;
    sprite->type = 6;
    sprite->tag = 0;
    sprite->flags = 0;
    sprite->shareCount = 1;
    sprite->currentBMInfo = bmInfoList[currentFrame];
    sprite->currentFrame = currentFrame;
    sprite->updateInterval = updateInterval;
    sprite->nextUpdateTime = 0;
    sprite->skipFrames = skipFrames;
    sprite->definition = definition;
    if (_t3dAddItemToList(world, sprite)) {
        t3dRemoveEntryFromDictionary(world, tag);
        _t3dRemoveItemFromList(world, definition);
    }
    bmInfo = bmInfoList + numFrames;
    while (bmInfo-- > bmInfoList)
        t3dShareObject((T3D_OBJECT*)**bmInfo);
done:
    return definition;

failed:
    if (definition && !memory)
        t3dFreeMemory(definition);
    return 0;
}
