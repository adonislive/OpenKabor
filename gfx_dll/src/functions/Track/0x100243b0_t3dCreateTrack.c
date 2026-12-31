/* 0x100243b0 t3dCreateTrack: makes a track that plays the definition: a copy of its default instance, in the memory given or in new memory, with
   the tag behind it. When the tag is there already, the track stays out of the dictionary. The definition has one user more. Gives the
   track; the 0 never comes: t3dAllocateMemory 0x10081140 ends the program without memory, and the world refuses no track. */
#include <string.h>
#include <windows.h>
#include "Track.h"

void* __cdecl t3dAllocateMemory(unsigned int size);                             /* 0x10081140 */
void __cdecl t3dFreeMemory(void* memory);                                       /* 0x100813a0 */
int __cdecl _t3dAddItemToList(T3D_WORLD* world, void* item);                    /* 0x1001b540 */
int __cdecl _t3dRemoveItemFromList(T3D_WORLD* world, void* item);               /* 0x1001bc40 */
int __cdecl t3dAddEntryToDictionary(T3D_WORLD* world, void* object);            /* 0x10011f70 */

T3D_TRACKINSTANCE* __cdecl t3dCreateTrack(T3D_WORLD* world, void* memory, const char* tag, T3D_TRACKDEFINITION* definition)   /* 0x100243b0 */
{
    T3D_TRACKINSTANCE* track;

    track = (T3D_TRACKINSTANCE*)memory;
    if (!track) {
        unsigned int size = sizeof(T3D_TRACKINSTANCE);     /* as s3dCalcTrackAllocSize 0x10024390 */

        if (tag)
            size += strlen(tag) + 1;
        track = (T3D_TRACKINSTANCE*)t3dAllocateMemory(size);
        if (!track)
            goto failed;
    }
    *track = *(definition->frames ? definition->frames->defaultInstance : definition->packedFrames->defaultInstance);
    track->tag = 0;
    track->flags = 0;
    track->shareCount = 0;
    track->timing.updateTime = track->timing.updateInterval + world->time;
    if (memory)
        track->flags |= 0x20;
    if (tag) {
        track->tag = (char*)(track + 1);
        strcpy(track->tag, tag);
    } else {
        track->tag = 0;
    }
    if (_t3dAddItemToList(world, track)) {
        OutputDebugStringA("t3dCreateTrack: AddItemToList failed\n");
        goto failed;
    }
    if (tag && t3dAddEntryToDictionary(world, track) < 0) {
        _t3dRemoveItemFromList(world, track);
        goto failed;
    }
    definition->shareCount++;
    return track;

failed:
    if (track && !memory)
        t3dFreeMemory(track);
    return 0;
}
