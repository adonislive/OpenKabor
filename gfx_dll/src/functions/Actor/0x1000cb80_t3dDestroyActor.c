/* 0x1000cb80 t3dDestroyActor: frees an actor: destroys the particle emitters bound to it, tells its callback, takes it out of the regions it
   touches, the active AIs, the visibility library, the dictionary and the world's list, lets go of its sprites and its
   colors (dmrgbTrack), and frees its light, volumes and tag. Of the objects in its reference set only the particle clouds are
   destroyed. Gives what _t3dRemoveItemFromList 0x1001bc40 gave. */
#include "Actor.h"

extern T3D_DATATYPE nFreeInstanceMessage;           /* 0x100da120: the message: 0x40 */

int __cdecl t3dDestroyActor(T3D_WORLD* world, T3D_ACTORINSTANCE* actor)   /* 0x1000cb80 */
{
    T3D_OBJECT** sprite;
    void** object;
    unsigned int count;
    int result;

    t3dParticleSystemDestroyBoundEmitters(actor);
    actor->definition->callback(&nFreeInstanceMessage, world, actor);   /* 0x100da120 */
    t3dRemoveObjectFromTouchedRegions(world, actor);
    if (actor->activeAI)
        _t3dRemoveActiveAI(world, (T3D_OBJECT*)actor);
    actor->definition->shareCount--;
    if (actor->pointLight)
        t3dDestroyPointLight(world, actor->pointLight);
    if (actor->dmrgbTrack) {
        t3dUnshareObject(actor->dmrgbTrack);
        s3dDestroyDMRGBTrack(world, actor->dmrgbTrack);
    }
    if (actor->otherRegionNumbers)
        t3dFreeMemory(actor->otherRegionNumbers);
    t3dDestroyVolume(world, actor->renderVolume);
    t3dDestroyVolume(world, actor->collisionVolume);
    sprite = actor->sprites + actor->definition->numSprites;
    while (sprite-- > actor->sprites) {
        switch ((*sprite)->type) {
        case 0:
        case 0x4d:
            continue;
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
        }
    }
    t3dFreeMemory(actor->sprites);
    t3dDPVSRemoveActor(actor);
    object = actor->refObjects;
    for (count = actor->numRefObjects; count; count--) {
        if (*object) {
            if (*(int*)*object != 0x4d)
                object++;
            else
                t3dDestroyParticleCloud(world, (struct T3D_PARTICLECLOUDINSTANCE**)object); /* takes itself out of the set, so the next one moves here */
        }
    }
    if (actor->refObjects)
        t3dFreeMemory(actor->refObjects);
    if (actor->flags & 1)
        t3dRemoveEntryFromDictionary(world, actor->tag);
    result = _t3dRemoveItemFromList(world, actor);
    if (actor->tag && actor->tag != (char*)0x42424242)      /* nothing in this DLL gives a tag that value */
        t3dFreeMemory(actor->tag);
    t3dFreeMemory(actor);
    return result;
}
