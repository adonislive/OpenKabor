/* 0x1000c0d0 t3dCreateActorEx: makes a new actor. It starts as a copy of the actor that stands for the definition (defaultInstance), and gets
   its own tag, volumes, light and list of sprites. What is not given comes from the definition: the place (location 0; one with a light
   needs it, for the light's place is read from it), the collision volume, the scale and the radius (0). A render volume that is given, a sphere or a
   sphylinder, sets both of them when the scale is 0. Hierarchical sprites are copied when the definition has flag 0x04000000, particle clouds
   are always made new, the other sprites are shared. flag: it goes by its sprite's bounding box (flag 0x10000000). Gives the actor, or 0 when
   the place is in no region, a volume or a sprite has an unknown type or the callback refused it. What was made is freed then. The DLL's
   own mistakes: the list of sprites and the copies of hierarchical sprites are not freed, and the actor is not taken out of the regions it
   was already put into. */
#include <string.h>
#include "Actor.h"

extern T3D_DATATYPE _t3dgnInitInstanceMessage;           /* 0x100da114: the message: 0x3e */

T3D_ACTORINSTANCE* __cdecl t3dCreateActorEx(T3D_WORLD* world, T3D_ACTORDEFINITION* definition, const char* tag,
    T3D_LOCATION* location, Volume* collision, Volume* render, float scale, float radius, int flag,
    void* userData)   /* 0x1000c0d0 */
{
    unsigned int i = 0;
    T3D_ACTORINSTANCE* actor;
    T3D_OBJECT** sprite;
    T3D_OBJECT** original;
    T3D_HIERARCHICALSPRITEINSTANCE* copy;
    unsigned int j;

    actor = (T3D_ACTORINSTANCE*)t3dAllocateMemory(sizeof(T3D_ACTORINSTANCE));
    if (actor) {
        *actor = *definition->defaultInstance;
        actor->number = -1;
        actor->flags = actor->flags & 0xe8000000 | 0x28000000;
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
        actor->surfacePitchType = 0;
        actor->scaledAmbient = 0;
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
        if (!collision)
            actor->collisionVolume = t3dDuplicateVolume(world, definition->defaultInstance->collisionVolume);
        else
            actor->collisionVolume = t3dDuplicateVolume(world, collision);
        if (!actor->collisionVolume)
            goto fail;
        if (actor->collisionVolume->type == 4)
            ((T3D_SPHERELISTINSTANCE*)actor->collisionVolume)->actor = actor;
        if (render) {
            actor->renderVolume = t3dDuplicateVolume(world, render);
            if (!actor->renderVolume)
                goto fail;
            if (scale == 0.0f) {
                switch (actor->renderVolume->type) {
                case 0x2a:
                    radius = scale = ((Sphere*)actor->renderVolume)->radius;
                    break;
                case 0x2c:
                    radius = scale = ((Sphylinder*)actor->renderVolume)->radius;
                    break;
                }
            }
        } else
            actor->renderVolume = 0;
        if (scale == 0.0f)
            scale = definition->defaultInstance->scaleFactor;
        if (radius == 0.0f)
            radius = definition->defaultInstance->boundingRadius;
        actor->boundingRadius = radius;
        actor->scaleFactor = scale;
        if (definition->defaultInstance->pointLight) {
            actor->pointLight = t3dDuplicatePointLightEx(world, definition->defaultInstance->pointLight, &location->position, 1);
            if (!actor->pointLight)
                goto fail;
        } else
            actor->pointLight = 0;
        actor->field_58 = 0;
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
        actor->sprites = (T3D_OBJECT**)t3dAllocateMemory(definition->numSprites * sizeof(T3D_OBJECT*));
        if (!actor->sprites)
            goto fail;
        memcpy(actor->sprites, definition->defaultInstance->sprites, definition->numSprites * sizeof(T3D_OBJECT*));
        if (_t3dAddItemToList(world, actor))
            goto fail;
        if (flag)
            actor->flags |= 0x10000000;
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
            case 0x48:
            case 0x51:
                t3dShareObject(*sprite);
                break;
            case 0x14:
                if (definition->flags & 0x4000000) {
                    copy = t3dDuplicateHierarchicalSprite(world, (T3D_HIERARCHICALSPRITEINSTANCE*)*sprite,
                        ((T3D_HIERARCHICALSPRITEINSTANCE*)*sprite)->definition->defaultInstance->collisionVolume);
                    copy->actor = actor;
                    *sprite = (T3D_OBJECT*)copy;
                    t3dShareObject(copy);
                } else
                    t3dShareObject(*sprite);
                break;
            case 0x4c:
                *sprite = (T3D_OBJECT*)t3dCreateParticleCloud(world, (struct PCloudDef*)*sprite, &actor->location.position, 0, 0);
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
                original = definition->defaultInstance->sprites;
                for (j = 0; j < i; j++, original++, sprite++) {
                    switch ((*original)->type) {
                    case 6:
                    case 8:
                    case 0xa:
                    case 0xc:
                    case 0x12:
                    case 0x48:
                    case 0x51:
                        t3dUnshareObject(*sprite);
                        break;
                    case 0x14:
                        t3dUnshareObject(*sprite);
                        break;
                    case 0x4c:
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
