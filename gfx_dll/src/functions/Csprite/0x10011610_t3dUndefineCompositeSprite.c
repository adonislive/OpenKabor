/* 0x10011610 t3dUndefineCompositeSprite: frees a definition and its default instance when nothing else uses them. The 3D sprites of its
   components have one user less, and are freed when that was the last. Gives 0, or -49852 while one of the two is still used. */
#include "Csprite.h"

int __cdecl t3dUndefineCompositeSprite(T3D_WORLD* world, CompositeSpriteDefinition* definition)   /* 0x10011610 */
{
    CompositeSprite* sprite = definition->defaultInstance;
    CompositeComponent* component;
    CompositeComponent* last;
    int result;

    if (definition->shareCount != 1 || sprite->shareCount != 1)
        return -49852;
    t3dDestroyVolume(world, sprite->collisionVolume);
    if (sprite->flags & 1)
        t3dRemoveEntryFromDictionary(world, sprite->tag);
    _t3dRemoveItemFromList(world, sprite);
    last = sprite->components + definition->numComponents;
    for (component = sprite->components; component < last; component++) {
        switch (component->sprite->type) {
        case 0x00:
            break;
        case 0x0c:
            t3dUnshareObject(component->sprite);
            t3dDestroy3DSprite(world, component->sprite);
            break;
        default:
            DebugBreak();
        }
    }
    t3dFreeMemory(sprite->components);
    if (sprite->tag)
        t3dFreeMemory(sprite->tag);
    t3dFreeMemory(sprite);
    if (definition->flags & 1)
        t3dRemoveEntryFromDictionary(world, definition->tag);
    result = _t3dRemoveItemFromList(world, definition);
    t3dFreeMemory(definition->transforms);
    if (definition->tag)
        t3dFreeMemory(definition->tag);
    t3dFreeMemory(definition);
    return result;
}
