/* 0x100112f0 _t3dDefineCompositeSprite: makes a composite sprite definition, with its own copy of the tag and of `transforms`, and
   its default instance (named as in the Mac and PPC clients, createAndInitializeVolumeObject here before). Each component is a 3D
   sprite, which has one user more, or none (0). `components` and `volume` are not copied: they become the default instance's and are
   freed with it. When a composite sprite definition has the tag already, that one is given back as it is. Gives 0 only when something
   else has the tag or a component is another kind of sprite. */
#include "Csprite.h"

CompositeSpriteDefinition* __cdecl _t3dDefineCompositeSprite(T3D_WORLD* world, const char* tag, unsigned int frameCount,
    unsigned int componentCount, FrameTrans* transforms, unsigned int frame, unsigned int interval, int skipFrames,
    CompositeComponent* components, const T3D_XYZ* center, Volume* volume, float radius)   /* 0x100112f0 */
{
    CompositeSpriteDefinition* definition;
    CompositeSprite* sprite;
    CompositeComponent* component;
    CompositeComponent* last;
    T3D_OBJECT* object;
    unsigned int size;

    definition = (CompositeSpriteDefinition*)t3dGetPointerFromDictionary(world, tag);
    if (definition) {
        if (definition->type != 0x11)
            definition = 0;
        goto done;
    }
    definition = (CompositeSpriteDefinition*)t3dAllocateMemory(sizeof(CompositeSpriteDefinition));
    if (!definition)
        goto done;
    definition->type = 0x11;
    definition->flags = 0;
    definition->shareCount = 1;
    definition->numFrames = frameCount;
    definition->numComponents = componentCount;
    definition->boundingRadius = radius;
    definition->tag = (char*)t3dAllocateMemory(strlen(tag) + 1);
    if (!definition->tag) {
        t3dFreeMemory(definition);
        definition = 0;
        goto done;
    }
    strcpy(definition->tag, tag);
    size = frameCount * componentCount * sizeof(FrameTrans);
    definition->transforms = (FrameTrans*)t3dAllocateMemory(size);
    if (!definition->transforms) {
        t3dFreeMemory(definition->tag);
        t3dFreeMemory(definition);
        definition = 0;
        goto done;
    }
    memcpy(definition->transforms, transforms, size);
    if (_t3dAddItemToList(world, definition)) {
        t3dFreeMemory(definition->tag);
        t3dFreeMemory(definition->transforms);
        t3dFreeMemory(definition);
        definition = 0;
        goto done;
    }
    if (t3dAddEntryToDictionary(world, definition) < 0) {
        _t3dRemoveItemFromList(world, definition);
        t3dFreeMemory(definition->tag);
        t3dFreeMemory(definition->transforms);
        t3dFreeMemory(definition);
        definition = 0;
        goto done;
    }
    sprite = (CompositeSprite*)t3dAllocateMemory(sizeof(CompositeSprite));
    if (!sprite) {
        t3dRemoveEntryFromDictionary(world, tag);
        _t3dRemoveItemFromList(world, definition);
        t3dFreeMemory(definition->tag);
        t3dFreeMemory(definition->transforms);
        t3dFreeMemory(definition);
        definition = 0;
        goto done;
    }
    definition->defaultInstance = sprite;
    sprite->type = 0x12;
    sprite->tag = 0;
    sprite->flags = 0;
    sprite->shareCount = 1;
    sprite->currentFrame = frame;
    sprite->updateInterval = interval;
    sprite->nextUpdateTime = 0;
    sprite->skipFrames = skipFrames;
    sprite->centerOffset = *center;
    sprite->definition = definition;
    sprite->collisionVolume = volume;
    sprite->components = components;
    if (_t3dAddItemToList(world, sprite)) {
        t3dFreeMemory(sprite);
        t3dRemoveEntryFromDictionary(world, tag);
        _t3dRemoveItemFromList(world, definition);
        t3dFreeMemory(definition->tag);
        t3dFreeMemory(definition->transforms);
        t3dFreeMemory(definition);
        definition = 0;
        goto done;
    }
    last = components + componentCount;
    for (component = components; component < last; component++) {
        if (!component->sprite)
            component->sprite = (T3D_OBJECT*)&t3dgnNullDataType;   /* 0x10a47ed0 */
        object = component->sprite;
        switch (object->type) {
        case 0x00:
            break;
        case 0x0c:
            t3dShareObject(object);
            break;
        default:
            for (component--; component >= sprite->components; component--) {
                if (component->sprite->type == 0x0c)
                    t3dUnshareObject(component->sprite);
            }
            _t3dRemoveItemFromList(world, sprite);
            t3dFreeMemory(sprite);
            t3dRemoveEntryFromDictionary(world, tag);
            _t3dRemoveItemFromList(world, definition);
            t3dFreeMemory(definition->tag);
            t3dFreeMemory(definition->transforms);
            t3dFreeMemory(definition);
            definition = 0;
            goto done;
        }
    }
done:
    return definition;
}
