/* 0x1000c650 t3dDuplicateActorEx: makes a new actor that is a copy of another, with its own tag, volumes, light and list of sprites. What is
   not given comes from the other actor: the place (location 0; not when it has a light, whose place is read from location), both volumes, the
   scale and the radius (0). A render volume that is given, a sphere or a sphylinder, sets both of them when the scale is 0. Particle clouds
   are made new from their definitions, the other sprites are shared. Gives the actor, or 0 when the place is in no region, the collision
   volume or a sprite has an unknown type or the callback refused it. What was made is freed then, except the list of sprites, and the actor
   is not taken out of the regions it was already put into: the DLL's own mistakes.
   Another of them: it gives t3dCreateParticleCloud no place (a null pointer), and t3dInitPCloudInstBase 0x1005ca30 reads the place. So
   the program ends when the actor to copy has a particle cloud among its sprites. */
#include <string.h>
#include "Actor.h"
#include "Pcloud.h"

extern T3D_DATATYPE _t3dgnInitInstanceMessage;           /* 0x100da114: the message: 0x3e */

T3D_ACTORINSTANCE* __cdecl t3dDuplicateActorEx(T3D_WORLD* world, T3D_ACTORINSTANCE* original, const char* tag,
    T3D_LOCATION* location, Volume* collision, Volume* render, float scale, float radius,
    void* userData)   /* 0x1000c650 */
{
    unsigned int i = 0;
    T3D_ACTORINSTANCE* actor;
    T3D_ACTORDEFINITION* definition;
    T3D_OBJECT** sprite;
    unsigned int j;

    actor = (T3D_ACTORINSTANCE*)t3dAllocateMemory(sizeof(T3D_ACTORINSTANCE));
    if (actor) {
        *actor = *original;
        actor->flags = actor->flags & 0xe0000000 | 0x20000000;   /* not drawn, touches one region only: as the other; matrices to be made */
        actor->number = -1;
        actor->userData = userData;
        actor->activeAI = 0;
        actor->drawnLevelOfDetail = -1;
        actor->dmrgbTrack = 0;
        actor->numRefObjects = 0;
        actor->maxRefObjects = 0;
        actor->refObjects = 0;
        actor->renderVolume = 0;
        actor->collisionVolume = 0;
        actor->field_58 = 0;
        actor->otherRegionNumbers = 0;
        actor->sprites = 0;
        actor->tag = 0;
        if (tag) {
            actor->tag = (char*)t3dAllocateMemory(strlen(tag) + 1);
            if (!actor->tag)
                goto fail;
            strcpy(actor->tag, tag);
        }
        if (location)
            actor->location = *location;
        actor->location.regionNumber = t3dGetRegionNumberFromWorldAndXYZ(world, &actor->location.position);
        if (actor->location.regionNumber == (unsigned int)-1)
            goto fail;
        definition = actor->definition;
        if (!collision)
            actor->collisionVolume = t3dDuplicateVolume(world, original->collisionVolume);
        else
            actor->collisionVolume = t3dDuplicateVolume(world, collision);
        if (!actor->collisionVolume)
            goto fail;
        if (!render) {
            if (original->renderVolume)
                actor->renderVolume = t3dDuplicateVolume(world, original->renderVolume);
            else
                actor->renderVolume = 0;
        } else {
            actor->renderVolume = t3dDuplicateVolume(world, render);
            if (scale == 0.0f) {
                switch (render->type) {
                case 0x2a:
                    scale = radius = ((Sphere*)render)->radius;
                    break;
                case 0x2c:
                    scale = radius = ((Sphylinder*)render)->radius;
                    break;
                }
            }
        }
        actor->scaleFactor = scale == 0.0f ? original->scaleFactor : scale;
        actor->boundingRadius = radius == 0.0f ? original->boundingRadius : radius;
        if (original->pointLight) {
            actor->pointLight = t3dDuplicatePointLightEx(world, original->pointLight, &location->position, 1);
            if (!actor->pointLight)
                goto fail;
        } else
            actor->pointLight = 0;
        actor->field_58 = 0;
        actor->sprites = (T3D_OBJECT**)t3dAllocateMemory(definition->numSprites * sizeof(T3D_OBJECT*));
        if (!actor->sprites)
            goto fail;
        memcpy(actor->sprites, original->sprites, definition->numSprites * sizeof(T3D_OBJECT*));
        if (actor->flags & 0x80000000) {
            actor->maxOtherRegions = 0;
            actor->otherRegionNumbers = 0;
        } else {
            actor->maxOtherRegions = 8;
            actor->otherRegionNumbers = (unsigned int*)t3dAllocateMemory(8 * sizeof(unsigned int));
            if (!actor->otherRegionNumbers)
                goto fail;
        }
        actor->numOtherRegions = 0;
        if (_t3dAddItemToList(world, actor))
            goto fail;
        if (actor->tag && !t3dGetPointerFromDictionary(world, actor->tag) && t3dAddEntryToDictionary(world, actor) < 0)
            goto fail;
        if (t3dUpdateTouchedRegions(world, actor, actor->location.regionNumber) < 0)
            goto fail;
        sprite = actor->sprites;
        for (i = 0; i < definition->numSprites; i++, sprite++) {
            switch ((*sprite)->type) {
            case 6:
            case 8:
            case 0xa:
            case 0xc:
            case 0x12:
            case 0x14:
            case 0x48:
            case 0x51:
                t3dShareObject(*sprite);
                break;
            case 0x4d:
                *sprite = (T3D_OBJECT*)t3dCreateParticleCloud(world, ((T3D_PARTICLECLOUDINSTANCE*)*sprite)->definition, 0, 0, 0);
                if (!*sprite)
                    goto fail;
                t3dBindParticleCloudSpawn((struct T3D_PARTICLECLOUDINSTANCE*)*sprite, (T3D_OBJECT*)actor);
                break;
            case 0:
                break;
            default:
                goto fail;
            }
        }
        if (definition->callback(&_t3dgnInitInstanceMessage, world, actor) < 0) {   /* 0x100da114 */
fail:
            if (actor->sprites) {
                sprite = actor->sprites;
                for (j = 0; j < i; j++, sprite++) {
                    switch ((*sprite)->type) {
                    case 6:
                    case 8:
                    case 0xa:
                    case 0xc:
                    case 0x12:
                    case 0x14:
                    case 0x48:
                    case 0x51:
                        t3dUnshareObject(*sprite);
                        break;
                    case 0x4d:
                        t3dDestroyParticleCloud(world, (struct T3D_PARTICLECLOUDINSTANCE**)sprite);
                        break;
                    }
                }
            }
            if (actor->otherRegionNumbers)
                t3dFreeMemory(actor->otherRegionNumbers);
            if (actor->pointLight)
                t3dDestroyPointLight(world, actor->pointLight);
            if (actor->collisionVolume)
                t3dDestroyVolume(world, actor->collisionVolume);
            if (actor->renderVolume)
                t3dDestroyVolume(world, actor->renderVolume);
            if (actor->number != -1)
                _t3dRemoveItemFromList(world, actor);
            if (actor->flags & 1)
                t3dRemoveEntryFromDictionary(world, actor->tag);
            if (actor->tag)
                t3dFreeMemory(actor->tag);
            if (actor->refObjects)
                t3dFreeMemory(actor->refObjects);
            t3dFreeMemory(actor);
            return 0;
        }
        definition->shareCount++;
        t3dDPVSAddActor(world, actor);
    }
    return actor;
}
