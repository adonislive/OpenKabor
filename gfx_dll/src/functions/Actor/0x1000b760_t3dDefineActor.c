/* 0x1000b760 _t3dDefineActor (named as in the Mac and PPC clients, createAIObject here before): defines an actor: makes the definition
   (type 0x17) with its actions, callback and user data, and the actor (type 0x18) that stands for it, with the place, volumes, size
   and sprites a new actor starts from. An empty sprite is filled with the empty object, and so is every sprite of the gore models when
   censorship is on (t3dSetCensorship). flag: its actors touch only the region they are in (flag 0x80000000). Gives the definition; one
   of this tag that is there already is given back as it is. Gives 0 when the tag belongs to something else, a sprite has a type an
   actor cannot have or the callback refused it. The definition and the actor are freed then. The DLL's own mistake: an actor that was in
   the world's list already is not taken out of it. The cleanup after _t3dAddItemToList is written out in place, though it is the same
   as the cleanup at the end, which the compiler shares (the jne goes to the end). Written so, the block right after the call holds a
   zero (definition = 0), so the zero of lastRenderNumber and lastCollisionSearch lives across the call and gets esi; with a goto to
   the end it was a value of its own and got eax (18 bytes). */
#include <string.h>
#include "Actor.h"

extern T3D_DATATYPE nInitDefinitionMessage;           /* 0x100da118: the message: 0x3d */
extern int bCensorship;                    /* 0x10a4fa74: censorship on (t3dSetCensorship) */

int __cdecl t3dAIStubCallback(T3D_DATATYPE* message, T3D_WORLD* world, void* object);    /* 0x1000e860 */

T3D_ACTORDEFINITION* __cdecl _t3dDefineActor(T3D_WORLD* world, const char* tag, unsigned int actionCount,
    ActorAction* actions, AICallback callback, void* userData, T3D_LOCATION* location,
    Volume* collision, Volume* render, float scale, float radius, unsigned int action,
    T3D_OBJECT** sprites, int flag)   /* 0x1000b760 */
{
    T3D_ACTORDEFINITION* definition;
    T3D_ACTORINSTANCE* actor;
    ActorAction* oneAction;
    unsigned int count;
    unsigned int k;
    T3D_OBJECT** sprite;
    T3D_OBJECT** other;

    definition = (T3D_ACTORDEFINITION*)t3dGetPointerFromDictionary(world, tag);
    if (definition) {
        if (definition->type != 0x17)
            definition = 0;
    } else {
        definition = (T3D_ACTORDEFINITION*)t3dAllocateMemory(sizeof(T3D_ACTORDEFINITION));
        if (definition) {
            definition->type = 0x17;
            definition->numActions = actionCount;
            definition->flags = 0;
            definition->shareCount = 1;
            if (!callback) {
                definition->callback = t3dAIStubCallback;
                callback = t3dAIStubCallback;
            } else
                definition->callback = callback;
            definition->userData = userData;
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
            count = 0;
            definition->actions = actions;
            oneAction = actions + actionCount;
            while (oneAction-- > actions)
                count += oneAction->numLevelsOfDetail;
            definition->numSprites = count;
            actor = (T3D_ACTORINSTANCE*)t3dAllocateMemory(sizeof(T3D_ACTORINSTANCE));
            if (!actor) {
                t3dRemoveEntryFromDictionary(world, tag);
                _t3dRemoveItemFromList(world, definition);
                t3dFreeMemory(definition->tag);
                t3dFreeMemory(definition);
                definition = 0;
                goto done;
            }
            definition->defaultInstance = actor;
            actor->type = 0x18;
            actor->tag = 0;
            if (!flag)
                actor->flags = 0;
            else
                actor->flags = 0x80000000;
            actor->location = *location;
            actor->scaleFactor = scale;
            actor->collisionVolume = 0;
            actor->renderVolume = 0;
            actor->boundingRadius = radius;
            actor->currentAction = action;
            actor->action = definition->actions + action;
            actor->numOtherRegions = 0;
            actor->maxOtherRegions = 0;
            actor->otherRegionNumbers = 0;
            actor->pointLight = 0;
            actor->field_58 = 0;
            actor->activeAI = 0;
            actor->userData = 0;
            for (k = 0; k < 9; k++) {
                (&actor->axes[0][0])[k] = 0.0f;
                (&actor->objectToWorld[0][0])[k] = 0.0f;
                (&actor->worldToObject[0][0])[k] = 0.0f;
            }
            actor->flags |= 0x20000000;
            actor->definition = definition;
            actor->field_D4[0] = 1.0e30f;
            actor->field_D4[1] = 1.0e30f;
            actor->field_D4[2] = 1.0e30f;
            actor->drawnLevelOfDetail = -1;
            actor->field_E4 = -1;
            actor->field_E8[0] = 1.0e30f;
            actor->field_E8[1] = 1.0e30f;
            actor->field_E8[2] = 1.0e30f;
            actor->collisionVolume = collision;
            actor->renderVolume = render;
            actor->sprites = (T3D_OBJECT**)t3dAllocateMemory(count * sizeof(T3D_OBJECT*));
            if (!actor->sprites) {
                t3dFreeMemory(actor);
                t3dRemoveEntryFromDictionary(world, tag);
                _t3dRemoveItemFromList(world, definition);
                t3dFreeMemory(definition->tag);
                t3dFreeMemory(definition);
                definition = 0;
                goto done;
            }
            memcpy(actor->sprites, sprites, count * sizeof(T3D_OBJECT*));
            actor->lastRenderNumber = 0;
            actor->lastCollisionSearch = 0;
            if (_t3dAddItemToList(world, actor)) {
                t3dFreeMemory(actor->sprites);
                t3dFreeMemory(actor);
                t3dRemoveEntryFromDictionary(world, tag);
                _t3dRemoveItemFromList(world, definition);
                t3dFreeMemory(definition->tag);
                t3dFreeMemory(definition);
                definition = 0;
                goto done;
            }
            sprite = actor->sprites + count;
            while (sprite-- > actor->sprites) {
                if (!*sprite)
                    *sprite = (T3D_OBJECT*)&t3dgnNullDataType;   /* 0x10a47ed0 */
                if (bCensorship && (!_strnicmp(tag, "ELFMEAT", 7) || !_strnicmp(tag, "OGMEAL", 6)   /* 0x10a4fa74 */
                        || !_strnicmp(tag, "DWARFMEAT", 9) || !_strnicmp(tag, "BLOODYPUNGEE", 12)
                        || !_strnicmp(tag, "HHEADSTAKE", 10) || !_strnicmp(tag, "JARBRAIN101", 11)
                        || !_strnicmp(tag, "JARFRL101", 9) || !_strnicmp(tag, "WLMHEAD200", 10)
                        || !_strnicmp(tag, "MTCHEAD200", 10) || !_strnicmp(tag, "FSGHEAD200", 10)
                        || !_strnicmp(tag, "SPIKEHEADHUM", 12)))
                    *sprite = (T3D_OBJECT*)&t3dgnNullDataType;   /* 0x10a47ed0 */
                switch ((*sprite)->type) {
                case 0xc:
                    if (flag)
                        (*sprite)->flags |= 0x80000000;      /* nothing in the DLL reads this flag of a 3D sprite */
                case 6:
                case 8:
                case 0xa:
                case 0x12:
                case 0x48:
                case 0x51:
                    t3dShareObject(*sprite);
                    break;
                case 0x14:
                case 0x4c:
                    t3dShareObject(*sprite);
                    break;
                case 0:
                    break;
                default:
                    for (other = actor->sprites + count - 1; other > sprite; other--) {
                        switch ((*other)->type) {
                        case 0xc:
                        case 6:
                        case 8:
                        case 0xa:
                        case 0x12:
                        case 0x48:
                        case 0x51:
                            t3dUnshareObject(*other);
                            break;
                        case 0x14:
                        case 0x4c:
                            t3dUnshareObject(*other);
                            break;
                        }
                    }
                    t3dFreeMemory(actor->sprites);
                    t3dFreeMemory(actor);
                    t3dRemoveEntryFromDictionary(world, tag);
                    _t3dRemoveItemFromList(world, definition);
                    t3dFreeMemory(definition->tag);
                    t3dFreeMemory(definition);
                    definition = 0;
                    goto done;
                }
            }
            if (callback(&nInitDefinitionMessage, world, definition) >= 0)   /* 0x100da118 */
                goto done;
            sprite = actor->sprites + count;
            while (sprite-- > actor->sprites) {
                switch ((*sprite)->type) {
                case 0xc:
                case 6:
                case 8:
                case 0xa:
                case 0x12:
                case 0x48:
                case 0x51:
                    t3dUnshareObject(*sprite);
                    break;
                case 0x14:
                case 0x4c:
                    t3dUnshareObject(*sprite);
                    break;
                }
            }
            t3dFreeMemory(actor->sprites);
            t3dFreeMemory(actor);
            t3dRemoveEntryFromDictionary(world, tag);
            _t3dRemoveItemFromList(world, definition);
            t3dFreeMemory(definition->tag);
            t3dFreeMemory(definition);
            definition = 0;
        }
    }
done:
    return definition;
}
