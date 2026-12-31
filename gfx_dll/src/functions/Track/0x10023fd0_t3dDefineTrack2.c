/* 0x10023fd0 _t3dDefineTrack2: a track definition with packed frames, its default instance and its tag, all in one piece of memory: the
   one given, or a new one. The frames are copied; when there are more than "skip" of them, that many are left out after each one, and the
   last one stays. With a definition of that tag there already, gives that one. 0 when it belongs to an object of another type. The DLL's
   own mistake: the code provides for tag being 0, but looks it up first, which crashes then. */
#include <string.h>
#include "Track.h"

void* __cdecl t3dAllocateMemory(unsigned int size);                             /* 0x10081140 */
void __cdecl t3dFreeMemory(void* memory);                                       /* 0x100813a0 */
void* __cdecl t3dGetPointerFromDictionary(T3D_WORLD* world, const char* tag);   /* 0x10012980 */
int __cdecl t3dAddEntryToDictionary(T3D_WORLD* world, void* object);            /* 0x10011f70 */
int __cdecl t3dRemoveEntryFromDictionary(T3D_WORLD* world, const char* tag);    /* 0x10012860 */
int __cdecl _t3dAddItemToList(T3D_WORLD* world, void* item);                    /* 0x1001b540 */
int __cdecl _t3dRemoveItemFromList(T3D_WORLD* world, void* item);               /* 0x1001bc40 */

static __inline unsigned int calcTrackDef2AllocSize(const char* tag, unsigned int count)   /* as s3dCalcTrackDef2AllocSize 0x10023fa0 */
{
    unsigned int size;

    size = sizeof(T3D_TRACKDEFINITION) + sizeof(PackedTrackFrames) + count * sizeof(S3D_PFRAMETRANSFORM) + sizeof(T3D_TRACKINSTANCE);
    if (tag)
        size += strlen(tag) + 1;
    return size;
}

T3D_TRACKDEFINITION* __cdecl _t3dDefineTrack2(T3D_WORLD* world, void* memory, const char* tag, unsigned int count,
                                                        unsigned int skip, S3D_PFRAMETRANSFORM* frames)   /* 0x10023fd0 */
{
    T3D_TRACKDEFINITION* definition = 0;                  /* the 0 is never used, but it puts definition ahead of total */
    PackedTrackFrames* part;
    T3D_TRACKINSTANCE* track;
    char* next;
    unsigned int total = count;

    definition = (T3D_TRACKDEFINITION*)t3dGetPointerFromDictionary(world, tag);
    if (definition)
        return definition->type == 0x15 ? definition : 0;
    if (memory) {
        definition = (T3D_TRACKDEFINITION*)memory;
    } else {
        definition = (T3D_TRACKDEFINITION*)t3dAllocateMemory(calcTrackDef2AllocSize(tag, count));
        if (!definition)
            goto failed;
    }
    definition->type = 0x15;
    definition->shareCount = 1;
    definition->flags = 0;
    if (memory)
        definition->flags |= 0x20;
    part = (PackedTrackFrames*)(definition + 1);
    definition->frames = 0;
    definition->packedFrames = part;
    next = (char*)(part + 1);
    if (tag) {
        definition->tag = next;
        next += strlen(tag) + 1;
        strcpy(definition->tag, tag);
    } else {
        definition->tag = 0;
    }
    if (skip > 0 && count > skip)
        count = (count - 2) / (skip + 1) + 2;
    part->numFrames = count;
    if (count) {
        part->frames = (S3D_PFRAMETRANSFORM*)next;
        next += count * sizeof(S3D_PFRAMETRANSFORM);
        if (count != total) {
            unsigned int from;
            unsigned int to;

            for (from = 0, to = 0; from < total; from += skip + 1, to++)
                part->frames[to] = frames[from];
            if (to < count) {
                part->frames[count - 1] = frames[total - 1];
                to++;
            }
            if (to != count)
                goto failed;
        } else {
            memcpy(part->frames, frames, count * sizeof(S3D_PFRAMETRANSFORM));
        }
    } else {
        part->frames = 0;
    }
    track = (T3D_TRACKINSTANCE*)next;
    part->defaultInstance = track;
    if (_t3dAddItemToList(world, definition))
        goto failed;
    if (t3dAddEntryToDictionary(world, definition) < 0) {
        _t3dRemoveItemFromList(world, definition);
        goto failed;
    }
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
    if (count <= 1)
        track->timing.toFrame = 0;
    track->timing.interpolationValue = 0.0f;
    track->timing.updateInterval = 1000;
    track->timing.updateTime = 0;
    track->timing.timeThisFrame = 0;
    track->definition = definition;
    if (_t3dAddItemToList(world, track)) {
        t3dRemoveEntryFromDictionary(world, tag);
        _t3dRemoveItemFromList(world, definition);
        goto failed;
    }
    return definition;

failed:
    if (definition && !memory)
        t3dFreeMemory(definition);
    return 0;
}
