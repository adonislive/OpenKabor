/* 0x1000be00 t3dUndefineActor: frees an actor definition that nothing else uses: tells its callback, then frees the actor that stands for it
   (defaultInstance) with its volumes and light, lets go of its sprites, and frees the actions and the definition. Gives 0; -49858 when
   others still use it (nothing is done then), -49832 when one of the sprites had an unknown type (the rest is freed all the same). */
#include "Actor.h"

extern T3D_DATATYPE nFreeDefinitionMessage;           /* 0x100da11c: the message: 0x41 */

int __cdecl t3dUndefineActor(T3D_WORLD* world, T3D_ACTORDEFINITION* definition)   /* 0x1000be00 */
{
    int result = 0;
    T3D_ACTORINSTANCE* actor;
    T3D_OBJECT** sprite;
    ActorAction* action;
    int removed;

    if (definition->shareCount != 1)
        return -49858;
    definition->callback(&nFreeDefinitionMessage, world, definition);   /* 0x100da11c */
    actor = definition->defaultInstance;
    if (actor->activeAI)
        _t3dRemoveActiveAI(world, (T3D_OBJECT*)actor);
    if (actor->pointLight)
        t3dDestroyPointLight(world, actor->pointLight);
    if (actor->flags & 1)
        t3dRemoveEntryFromDictionary(world, actor->tag);
    _t3dRemoveItemFromList(world, actor);
    sprite = actor->sprites + definition->numSprites;
    while (sprite-- > actor->sprites) {
        switch ((*sprite)->type) {
        case 8:
            t3dUnshareObject(*sprite);
            t3dDestroyBlitSprite(world, *sprite);
            break;
        case 0xa:
            t3dUnshareObject(*sprite);
            t3dDestroy2DSprite(world, *sprite);
            break;
        case 0xc:
            t3dUnshareObject(*sprite);
            t3dDestroy3DSprite(world, *sprite);
            break;
        case 0x48:
            t3dUnshareObject(*sprite);
            s3dDestroyDMSprite(world, *sprite);
            break;
        case 0x4c:                          /* the definition of a particle cloud */
            t3dUnshareObject(*sprite);
            break;
        case 0x51:
            t3dUnshareObject(*sprite);
            s3dDestroyStringSprite(world, *sprite);
            break;
        case 0x12:
            t3dUnshareObject(*sprite);
            t3dDestroyCompositeSprite(world, *sprite);
            break;
        case 0x14:
            t3dUnshareObject(*sprite);
            t3dDestroyHierarchicalSprite(world, *sprite);
            break;
        case 6:
            t3dUnshareObject(*sprite);
            t3dDestroySimpleSprite(world, *sprite);
            break;
        case 0:
            break;
        default:
            result = -49832;
            break;
        }
    }
    t3dFreeMemory(actor->sprites);
    t3dDestroyVolume(world, actor->renderVolume);
    t3dDestroyVolume(world, actor->collisionVolume);
    if (actor->otherRegionNumbers)
        t3dFreeMemory(actor->otherRegionNumbers);
    if (actor->tag)
        t3dFreeMemory(actor->tag);
    t3dFreeMemory(actor);
    if (definition->flags & 1)
        t3dRemoveEntryFromDictionary(world, definition->tag);
    removed = _t3dRemoveItemFromList(world, definition);
    if (!result)
        result = removed;
    action = definition->actions + definition->numActions;
    while (action-- > definition->actions)
        t3dFreeMemory(action->levelsOfDetail);
    t3dFreeMemory(definition->actions);
    if (definition->tag)
        t3dFreeMemory(definition->tag);
    t3dFreeMemory(definition);
    return result;
}
