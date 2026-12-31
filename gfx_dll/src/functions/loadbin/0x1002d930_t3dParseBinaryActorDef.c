/* 0x1002d930 _t3dParseBinaryActorDef: fragment type 0x14, an actor's definition: its actions with their levels of detail,
   and its sprites. Gives the definition from _t3dDefineActor 0x1000b760, 0 when that gives none. */
#include <string.h>
#include "WorldFile.h"
#include "Zoneapi.h"
#include "Ai.h"

typedef struct BinaryActorDef {
    int tag;
    unsigned int flags;                 /* 0x04: 1, 2: what data begins with; 0x40: its actors touch only the region they are in
                                           (_t3dDefineActor); 0x80: t3dgnSpriteVolumeOnlyDataType is its collision volume */
    int callback;                       /* 0x08: the reference to an AI, whose callback the actor gets */
    unsigned int numActions;            /* 0x0C */
    unsigned int numSprites;            /* 0x10 */
    int collisionVolume;                /* 0x14 */
    int data[1];                        /* 0x18: 1: the current action, 2: the location; then the actions with their levels of detail, the sprites,
                                           the size of the user data and the user data */
} BinaryActorDef;

void* __cdecl t3dAllocateMemory(unsigned int size);                                 /* 0x10081140 */
void __cdecl t3dFreeMemory(void* memory);                                                /* 0x100813a0 */
void __cdecl _t3dParseBinaryCopyAndDecode(void* to, const void* from, unsigned int size);            /* 0x1002b440 */
T3D_ACTORDEFINITION* __cdecl _t3dDefineActor(T3D_WORLD* world, const char* tag, unsigned int actionCount, ActorAction* actions,
    AICallback callback, void* userData, T3D_LOCATION* location, void* collision, void* render, float scale, float radius, unsigned int action,
    void** sprites, int flag);   /* 0x1000b760 */
int __cdecl t3dDestroyVolume(T3D_WORLD* world, void* volume);   /* 0x10025070 */

T3D_ACTORDEFINITION* __cdecl _t3dParseBinaryActorDef(T3D_BINARYLOADCONTEXT* file)   /* 0x1002d930 */
{
    BinaryActorDef* fragment = (BinaryActorDef*)file->fragment;
    AI* ai = (AI*)getReference(file, fragment->callback);
    int* data;
    AICallback callback;
    void* volume;
    int currentAction;
    T3D_LOCATION location;
    ActorAction* actions;
    ActorAction* action;
    ActorAction* end;
    LevelOfDetail* level;
    LevelOfDetail* lastLevel;
    void** sprites;
    void** sprite;
    void** lastSprite;
    void* userData;
    T3D_ACTORDEFINITION* definition;
    unsigned int i, size;

    if (ai)
        callback = ai->callback;
    else
        callback = 0;
    if (!(fragment->flags & 0x80)) {
        if (fragment->collisionVolume)
            volume = getReference(file, fragment->collisionVolume);
        else
            volume = &t3dgnNullDataType;   /* 0x10a47ed0 */
    } else
        volume = &t3dgnSpriteVolumeOnlyDataType;   /* 0x100f9314 */
    data = fragment->data;
    if (fragment->flags & 1)
        currentAction = *data++;
    else
        currentAction = 0;
    if (fragment->flags & 2) {
        location = *(T3D_LOCATION*)data;
        data += 7;
    } else
        memset(&location, 0, sizeof(location));
    actions = (ActorAction*)t3dAllocateMemory(fragment->numActions * sizeof(ActorAction));
    if (!actions)
        return 0;
    i = 0;
    end = actions + fragment->numActions;
    for (action = actions; action < end; action++) {
        action->numLevelsOfDetail = *data++;
        action->levelsOfDetail = (LevelOfDetail*)t3dAllocateMemory(action->numLevelsOfDetail * sizeof(LevelOfDetail));
        if (!action->levelsOfDetail) {
            for (action--; action >= actions; action--)
                t3dFreeMemory(action->levelsOfDetail);
            return 0;
        }
        lastLevel = action->levelsOfDetail + action->numLevelsOfDetail;
        for (level = action->levelsOfDetail; level < lastLevel; level++) {
            level->startDistance = *(float*)data++;
            level->endDistance = *(float*)data++;
            level->spriteIndex = i++;
        }
    }
    sprites = (void**)data;
    lastSprite = sprites + fragment->numSprites;
    for (sprite = sprites; sprite < lastSprite; sprite++) {
        *sprite = getReference(file, *data);
        data++;
    }
    size = *data++;
    if (size > 0) {
        userData = t3dAllocateMemory(size);
        if (!userData) {
            for (action = actions; action < end; action++)
                t3dFreeMemory(action->levelsOfDetail);
            t3dFreeMemory(actions);
            return 0;
        }
        _t3dParseBinaryCopyAndDecode(userData, data, size);
    } else
        userData = 0;
    definition = _t3dDefineActor(file->world, getFragmentTag(file, fragment->tag), fragment->numActions, actions, callback, userData,
                                &location, volume, &t3dgnNullDataType, 0, 0, currentAction, sprites, (fragment->flags >> 6) & 1);   /* 0x10a47ed0 */
    if (!definition) {
        if (userData)
            t3dFreeMemory(userData);
        t3dDestroyVolume(file->world, volume);
        for (action = actions; action < end; action++)
            t3dFreeMemory(action->levelsOfDetail);
        t3dFreeMemory(actions);
    } else if (file->loadFlags) {
        definition->flags |= 0x10;
        definition->defaultInstance->flags |= 0x10;
    }
    return definition;
}
