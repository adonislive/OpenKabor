/* 0x10015470 s3dCreateDMRGBTrack: makes a track of a definition that plays from now on, `cycles` times (0 or less: no end), at a speed
   (1: one frame in each update interval); never fails. The definition has one user more. */
#include "Dmsprite.h"

DMRGBTrack* __cdecl s3dCreateDMRGBTrack(T3D_WORLD* world, DMRGBTrackDefinition* definition, int cycles, float speed)   /* 0x10015470 */
{
    DMRGBTrack* track = (DMRGBTrack*)t3dAllocateMemory(sizeof(DMRGBTrack));

    if (track) {
        track->type = 0x4f;
        track->number = 0;
        track->tag = 0;
        track->flags = 0;
        track->shareCount = 0;
        track->timing.startFrame = definition->startFrame;
        track->timing.currentFrame = definition->startFrame;
        track->timing.startTime = world->time;
        track->timing.updateInterval = definition->updateInterval;
        track->timing.numCycles = 0;
        track->timing.numCyclesToPlay = cycles;
        track->timing.playSpeed = speed;
        track->timing.donePlaying = 0;
        track->definition = definition;
        if (_t3dAddItemToList(world, track)) {
            t3dFreeMemory(track);
            track = 0;
        } else
            t3dShareObject(definition);
    }
    return track;
}
