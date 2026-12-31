/* 0x10010e70 t3dDefineBlitSprite: makes a blit sprite definition with a tag, and its default instance, which draws `simpleSprite` with
   the render method `method`. The simple sprite has one user more. When a blit sprite definition has the tag already, that one is given
   back as it is. Gives 0 when something else has the tag. The other ways to 0 never come: t3dAllocateMemory 0x10081140
   ends the program without memory, and the world refuses no blit sprite. */
#include "BSprite.h"

BlitSpriteDefinition* __cdecl t3dDefineBlitSprite(T3D_WORLD* world, const char* tag, unsigned int method,
    T3D_OBJECT* simpleSprite)   /* 0x10010e70 */
{
    BlitSpriteDefinition* definition;
    BlitSprite* sprite;

    definition = (BlitSpriteDefinition*)t3dGetPointerFromDictionary(world, tag);
    if (definition) {
        if (definition->type != 7)
            definition = 0;
        goto done;
    }
    definition = (BlitSpriteDefinition*)t3dAllocateMemory(sizeof(BlitSpriteDefinition));
    if (!definition)
        goto done;
    definition->type = 7;
    definition->flags = 0;
    definition->shareCount = 1;
    definition->tag = (char*)t3dAllocateMemory(strlen(tag) + 1);
    if (!definition->tag) {
        t3dFreeMemory(definition);
        definition = 0;
        goto done;
    }
    strcpy(definition->tag, tag);
    if (_t3dAddItemToList(world, definition)) {
        t3dFreeMemory(definition->tag);
        t3dFreeMemory(definition);
        definition = 0;
        goto done;
    }
    if (t3dAddEntryToDictionary(world, definition) < 0) {
        _t3dRemoveItemFromList(world, definition);
        t3dFreeMemory(definition->tag);
        t3dFreeMemory(definition);
        definition = 0;
        goto done;
    }
    sprite = (BlitSprite*)t3dAllocateMemory(sizeof(BlitSprite));
    if (!sprite) {
        t3dRemoveEntryFromDictionary(world, tag);
        _t3dRemoveItemFromList(world, definition);
        t3dFreeMemory(definition->tag);
        t3dFreeMemory(definition);
        definition = 0;
        goto done;
    }
    definition->defaultInstance = sprite;
    sprite->type = 8;
    sprite->tag = 0;
    sprite->flags = 0;
    sprite->shareCount = 1;
    sprite->renderInfo.kind = 0;
    sprite->renderMethod = method;
    sprite->simpleSprite = simpleSprite;
    sprite->definition = definition;
    if (_t3dAddItemToList(world, sprite)) {
        t3dFreeMemory(sprite);
        t3dRemoveEntryFromDictionary(world, tag);
        _t3dRemoveItemFromList(world, definition);
        t3dFreeMemory(definition->tag);
        t3dFreeMemory(definition);
        definition = 0;
        goto done;
    }
    simpleSprite->shareCount++;
done:
    return definition;
}
