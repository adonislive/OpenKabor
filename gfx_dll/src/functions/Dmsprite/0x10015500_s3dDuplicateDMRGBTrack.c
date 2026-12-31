/* 0x10015500 s3dDuplicateDMRGBTrack: makes a copy of a track, with the same definition and the same timing (frame, start, cycles, speed)
   but without its tag; never fails. */
#include "Dmsprite.h"

DMRGBTrack* __cdecl s3dDuplicateDMRGBTrack(T3D_WORLD* world, DMRGBTrack* track)   /* 0x10015500 */
{
    DMRGBTrack* copy = (DMRGBTrack*)t3dAllocateMemory(sizeof(DMRGBTrack));

    if (copy) {
        copy->type = 0x4f;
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
