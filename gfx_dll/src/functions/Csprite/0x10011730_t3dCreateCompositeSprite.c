/* 0x10011730 t3dCreateCompositeSprite: makes a composite sprite of a definition: a copy of its default instance, without a tag, and with
   a collision volume of its own (a copy of the one given or, without one, of the default instance's). The definition and the 3D sprites
   of its components have one user more. Gives 0 for a collision volume of a type that
   t3dDuplicateVolume 0x10024ef0 does not know. */
#include "Csprite.h"

CompositeSprite* __cdecl t3dCreateCompositeSprite(T3D_WORLD* world, CompositeSpriteDefinition* definition,
    Volume* volume)   /* 0x10011730 */
{
    CompositeSprite* sprite;
    CompositeComponent* component;
    CompositeComponent* last;
    unsigned int size;

    sprite = (CompositeSprite*)t3dAllocateMemory(sizeof(CompositeSprite));
    if (sprite) {
        *sprite = *definition->defaultInstance;
        sprite->tag = 0;
        sprite->flags = 0;
        sprite->shareCount = 0;
        sprite->nextUpdateTime = sprite->updateInterval + world->time;
        if (volume)
            sprite->collisionVolume = t3dDuplicateVolume(world, volume);
        else
            sprite->collisionVolume = t3dDuplicateVolume(world, definition->defaultInstance->collisionVolume);
        if (!sprite->collisionVolume) {
            t3dFreeMemory(sprite);
            return 0;
        }
        size = definition->numComponents * sizeof(CompositeComponent);
        sprite->components = (CompositeComponent*)t3dAllocateMemory(size);
        if (!sprite->components) {
            t3dFreeMemory(sprite);
            return 0;
        }
        memcpy(sprite->components, definition->defaultInstance->components, size);
        if (_t3dAddItemToList(world, sprite)) {
            t3dFreeMemory(sprite->components);
            t3dFreeMemory(sprite);
            return 0;
        }
        last = sprite->components + definition->numComponents;
        for (component = sprite->components; component < last; component++) {
            switch (component->sprite->type) {
            case 0x00:
                break;
            case 0x0c:
                t3dShareObject(component->sprite);
                break;
            default:
                DebugBreak();
            }
        }
        definition->shareCount++;
    }
    return sprite;
}
