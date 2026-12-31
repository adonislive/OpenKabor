/* 0x10011850 t3dDuplicateCompositeSprite: makes a copy of a composite sprite, without its tag, and with a collision volume of its own (a
   copy of the one given or, without one, of the sprite's). The definition and the 3D sprites of its components have one user more. Gives
   0 for a collision volume of a type that t3dDuplicateVolume 0x10024ef0 does not know. */
#include "Csprite.h"

CompositeSprite* __cdecl t3dDuplicateCompositeSprite(T3D_WORLD* world, CompositeSprite* sprite,
    Volume* volume)   /* 0x10011850 */
{
    CompositeSprite* copy;
    CompositeComponent* component;
    CompositeComponent* last;
    unsigned int size;

    copy = (CompositeSprite*)t3dAllocateMemory(sizeof(CompositeSprite));
    if (copy) {
        *copy = *sprite;
        copy->tag = 0;
        copy->flags = 0;
        copy->shareCount = 0;
        copy->nextUpdateTime = copy->updateInterval + world->time;
        if (!volume)
            copy->collisionVolume = t3dDuplicateVolume(world, sprite->collisionVolume);
        else
            copy->collisionVolume = t3dDuplicateVolume(world, volume);
        if (!copy->collisionVolume) {
            t3dFreeMemory(copy);
            return 0;
        }
        size = copy->definition->numComponents * sizeof(CompositeComponent);
        copy->components = (CompositeComponent*)t3dAllocateMemory(size);
        if (!copy->components) {
            t3dDestroyVolume(world, copy->collisionVolume);
            t3dFreeMemory(copy);
            return 0;
        }
        memcpy(copy->components, sprite->components, size);
        if (_t3dAddItemToList(world, copy)) {
            t3dDestroyVolume(world, copy->collisionVolume);
            t3dFreeMemory(copy->components);
            t3dFreeMemory(copy);
            return 0;
        }
        last = copy->components + copy->definition->numComponents;
        for (component = copy->components; component < last; component++) {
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
        copy->definition->shareCount++;
    }
    return copy;
}
