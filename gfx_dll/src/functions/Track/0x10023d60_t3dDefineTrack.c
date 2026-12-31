/* 0x10023d60 _t3dDefineTrack: makes a track definition with the frames as they are, and its default instance; the frames are not copied
   but belong to the definition from then on. When a track definition has the tag already, that one is given back as it is, and the frames
   stay the caller's. Gives 0 only when something else has the tag. */
#include <string.h>
#include <windows.h>
#include "Track.h"

void* __cdecl t3dAllocateMemory(unsigned int size);                             /* 0x10081140 */
void __cdecl t3dFreeMemory(void* memory);                                       /* 0x100813a0 */
void* __cdecl t3dGetPointerFromDictionary(T3D_WORLD* world, const char* tag);   /* 0x10012980 */
int __cdecl t3dAddEntryToDictionary(T3D_WORLD* world, void* object);            /* 0x10011f70 */
int __cdecl t3dRemoveEntryFromDictionary(T3D_WORLD* world, const char* tag);    /* 0x10012860 */
int __cdecl _t3dAddItemToList(T3D_WORLD* world, void* item);                    /* 0x1001b540 */
int __cdecl _t3dRemoveItemFromList(T3D_WORLD* world, void* item);               /* 0x1001bc40 */

T3D_TRACKDEFINITION* __cdecl _t3dDefineTrack(T3D_WORLD* world, const char* tag, unsigned int count, T3D_FRAMETRANSFORM* frames) /* 0x10023d60 */
{
    T3D_TRACKDEFINITION* definition;
    TrackFrames* part;
    T3D_TRACKINSTANCE* track;

    definition = (T3D_TRACKDEFINITION*)t3dGetPointerFromDictionary(world, tag);
    if (definition) {
        if (definition->type == 0x15)
            return definition;
        OutputDebugStringA("DefineTrack: Tag already exists for another data type\n");
        return 0;
    }
    definition = (T3D_TRACKDEFINITION*)t3dAllocateMemory(sizeof(T3D_TRACKDEFINITION) + sizeof(TrackFrames));
    if (!definition) {
        OutputDebugStringA("DefineTrack: Error allocating memory\n");
        return 0;
    }
    part = (TrackFrames*)(definition + 1);
    definition->frames = part;
    definition->packedFrames = 0;
    definition->type = 0x15;
    definition->shareCount = 1;
    part->numFrames = count;
    definition->tag = (char*)t3dAllocateMemory(strlen(tag) + 1);
    if (!definition->tag) {
        OutputDebugStringA("DefineTrack: Allocation of TAG space failed\n");
        t3dFreeMemory(definition);
        return 0;
    }
    strcpy(definition->tag, tag);
    part->frames = frames;
    if (_t3dAddItemToList(world, definition)) {
        OutputDebugStringA("DefineTrack: AddItemToList failed\n");
        t3dFreeMemory(definition->tag);
        t3dFreeMemory(definition);
        return 0;
    }
    if (t3dAddEntryToDictionary(world, definition) < 0) {
        OutputDebugStringA("DefineTrack: AddEntryToDictionary failed\n");
        _t3dRemoveItemFromList(world, definition);
        t3dFreeMemory(definition->tag);
        t3dFreeMemory(definition);
        return 0;
    }
    track = (T3D_TRACKINSTANCE*)t3dAllocateMemory(sizeof(T3D_TRACKINSTANCE));
    if (!track) {
        OutputDebugStringA("DefineTrack: Allocation of DEFAULT INSTANCE failed.\n");
        t3dRemoveEntryFromDictionary(world, tag);
        _t3dRemoveItemFromList(world, definition);
        t3dFreeMemory(definition->tag);
        t3dFreeMemory(definition);
        return 0;
    }
    part->defaultInstance = track;
    track->type = 0x16;
    track->tag = 0;
    track->flags = 0;
    track->shareCount = 1;
    track->timing.interpolate = 1;
    track->timing.oneCycle = 0;
    track->timing.numCycles = 0;
    track->timing.speed = 1.0f;
    track->timing.fromFrame = 0;
    track->timing.toFrame = 1;
    if (definition->frames->numFrames <= 1)
        track->timing.toFrame = 0;
    track->timing.interpolationValue = 0.0f;
    track->timing.updateInterval = 1000;
    track->timing.updateTime = 0;
    track->timing.timeThisFrame = 0;
    track->definition = definition;
    if (_t3dAddItemToList(world, track)) {
        OutputDebugStringA("DefineTrack: AddItemToList of default instance failed\n");
        t3dFreeMemory(definition->frames->defaultInstance);
        t3dRemoveEntryFromDictionary(world, tag);
        _t3dRemoveItemFromList(world, definition);
        t3dFreeMemory(definition->tag);
        t3dFreeMemory(definition);
        return 0;
    }
    return definition;
}
