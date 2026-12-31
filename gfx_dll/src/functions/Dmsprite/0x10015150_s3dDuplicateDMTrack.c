/* 0x10015150 s3dDuplicateDMTrack: makes a copy of a track, with the same definition and the same timing (frame, start, cycles, speed)
   but without its tag; never fails. */
#include "Dmsprite.h"

DMTrack* __cdecl s3dDuplicateDMTrack(T3D_WORLD* world, DMTrack* track)   /* 0x10015150 */
{
    DMTrack* copy = (DMTrack*)t3dAllocateMemory(sizeof(DMTrack));

    if (copy) {
        copy->type = 0x4a;
        copy->number = 0;
        copy->tag = 0;
        copy->flags = 0;
        copy->shareCount = 0;
        copy->timing = track->timing;
        copy->definition = track->definition;
        if (_t3dAddItemToList(world, copy)) {
            t3dFreeMemory(copy);
            copy = 0;
        } else
            t3dShareObject(copy->definition);
    }
    return copy;
}
