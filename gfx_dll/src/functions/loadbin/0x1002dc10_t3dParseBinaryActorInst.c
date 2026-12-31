/* 0x1002dc10 _t3dParseBinaryActorInst: fragment type 0x15, an actor; the name is the one in its error messages. Gives the actor
   from t3dCreateActorEx 0x1000c0d0, 0 when that gives none, and 0x12345678 for one that is left out, for an actor stands there already
   (s3dActorIsDup 0x10020070). The DLL's own mistakes: without its definition the function returns a variable it has not
   set, and for an actor without a place (flag 2 not set) the place is read through a NULL pointer when the actor cannot be made
   (t3dCreateActorEx 0x1000c0d0 says when), or while actors that stand in the same place are left out. */
#include "WorldFile.h"
#include "Zoneapi.h"

typedef struct BinaryActorInst {
    int tag;
    int definition;                     /* 0x04 */
    unsigned int flags;                 /* 0x08: 1, 2, 4, 8, 0x100: what data begins with; 0x20: it goes to the active AIs; 0x80:
                                           t3dgnSpriteVolumeOnlyDataType is its collision volume; 0x200: it goes by its sprite's bounding box
                                           (t3dCreateActorEx) */
    int collisionVolume;                /* 0x0C */
    int data[1];                        /* 0x10: 1: the current action, 2: the location, 4: the radius, 8: the scale, 0x100: the color track; then
                                           the size of the user data and the user data */
} BinaryActorInst;

void* __cdecl t3dAllocateMemory(unsigned int size);                                 /* 0x10081140 */
void __cdecl t3dFreeMemory(void* memory);                                                /* 0x100813a0 */
void __cdecl _t3dParseBinaryCopyAndDecode(void* to, const void* from, unsigned int size);            /* 0x1002b440 */
int __cdecl s3dActorIsDup(const T3D_LOCATION* from);                    /* 0x10020070; its S3D_ACTOR_DUP (S3ddups.h, C++) has the same layout */
int __cdecl ftxtdebug(const char* format, ...);   /* 0x10010d70 */
T3D_OBJECT* __cdecl t3dCreateActorEx(T3D_WORLD* world, T3D_OBJECT* definition, const char* tag, T3D_LOCATION* location,
    void* collision, void* render, float scale, float radius, int flag, void* userData);   /* 0x1000c0d0 */
int __cdecl t3dDestroyVolume(T3D_WORLD* world, void* volume);   /* 0x10025070 */
int __cdecl t3dSetActorDMRGBTrack(T3D_OBJECT* actor, void* track);   /* 0x1000e6b0 */
int __cdecl t3dSetActorCurrentAction(T3D_OBJECT* actor, unsigned int action);   /* 0x1000d320 */
int __cdecl _t3dAppendItemToActiveAIList(T3D_WORLD* world, T3D_OBJECT* object);   /* 0x1000b060 */

T3D_OBJECT* __cdecl _t3dParseBinaryActorInst(T3D_BINARYLOADCONTEXT* file)   /* 0x1002dc10 */
{
    BinaryActorInst* fragment = (BinaryActorInst*)file->fragment;
    int* data;
    void* volume;
    int action;
    T3D_LOCATION* location;
    float radius, scale;
    void* rgbTrack;
    void* userData;
    unsigned int size;
    T3D_OBJECT* definition;
    T3D_OBJECT* actor;
    int flag;

    if (!(fragment->flags & 0x80)) {
        if (fragment->collisionVolume)
            volume = getReference(file, fragment->collisionVolume);
        else
            volume = 0;
    } else
        volume = &t3dgnSpriteVolumeOnlyDataType;   /* 0x100f9314 */
    data = fragment->data;
    if (fragment->flags & 1)
        action = *data++;
    if (fragment->flags & 2) {
        location = (T3D_LOCATION*)data;
        data += 7;
    } else
        location = 0;
    if (fragment->flags & 4)
        *(int*)&radius = *data++;        /* read as a whole word: as a float, the flags end up in another register */
    else
        radius = 0.0f;
    if (fragment->flags & 8)
        scale = *(float*)data++;
    else
        scale = 0.0f;
    if (fragment->flags & 0x100) {
        rgbTrack = getReference(file, *data);
        data++;
    } else
        rgbTrack = 0;
    if (s3dActorIsDup(location))
        return (T3D_OBJECT*)0x12345678;
    size = *data;
    if (size > 0) {
        userData = t3dAllocateMemory(size);
        if (!userData)
            return 0;
        data++;
        _t3dParseBinaryCopyAndDecode(userData, data, size);
    } else
        userData = 0;
    definition = (T3D_OBJECT*)getReference(file, fragment->definition);
    if (!definition) {
        ftxtdebug("_t3dParseBinaryActorInst: missing actordef for \"%s\"\n", getFragmentTag(file, fragment->definition));
        return actor;
    }
    if (fragment->flags & 0x200)
        flag = 1;
    else
        flag = 0;
    definition->flags |= 0x4000000;     /* each actor gets its own copy of a hierarchical sprite */
    actor = t3dCreateActorEx(file->world, definition, getFragmentTag(file, fragment->tag), location, volume, 0, scale, radius,
                             flag, userData);
    if (volume)
        t3dDestroyVolume(file->world, volume);
    if (actor) {
        if (rgbTrack)
            t3dSetActorDMRGBTrack(actor, rgbTrack);
        if (fragment->flags & 1)
            t3dSetActorCurrentAction(actor, action);
        if (fragment->flags & 0x20)
            _t3dAppendItemToActiveAIList(file->world, actor);
        if (file->loadFlags)
            actor->flags |= 0x10;
    } else {
        ftxtdebug("_t3dParseBinaryActorInst: unable to create actor \"%s\" location (%f, %f, %f).\n",
                        getFragmentTag(file, fragment->definition), location->position.x, location->position.y, location->position.z);
        if (userData)
            t3dFreeMemory(userData);
    }
    return actor;
}
