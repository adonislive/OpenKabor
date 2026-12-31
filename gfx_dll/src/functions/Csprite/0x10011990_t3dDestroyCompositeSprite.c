/* 0x10011990 t3dDestroyCompositeSprite: frees a composite sprite when nothing uses it, and its collision volume. Its definition and the
   3D sprites of its components have one user less, and those sprites are freed when that was the last. Gives 0, or -49851 while it is
   still used. */
#include "Csprite.h"

int __cdecl t3dDestroyCompositeSprite(T3D_WORLD* world, CompositeSprite* sprite)   /* 0x10011990 */
{
    CompositeComponent* component;
    CompositeComponent* last;
    int result;

    if (sprite->shareCount)
        return -49851;
    sprite->definition->shareCount--;
    t3dDestroyVolume(world, sprite->collisionVolume);
    if (sprite->flags & 1)
        t3dRemoveEntryFromDictionary(world, sprite->tag);
    result = _t3dRemoveItemFromList(world, sprite);
    last = sprite->components + sprite->definition->numComponents;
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
    return result;
}
