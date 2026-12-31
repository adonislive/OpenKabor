/* 0x10015080 s3dCreateDMTrack: makes a track of a definition that plays from now on, `cycles` times (0 or less: no end), at a speed (1:
   one frame in each update interval). The definition has one user more. The 0 for no memory never comes: t3dAllocateMemory 0x10081140
   ends the program then. */
#include "Dmsprite.h"

DMTrack* __cdecl s3dCreateDMTrack(T3D_WORLD* world, DMTrackDefinition* definition, int cycles, float speed)   /* 0x10015080 */
{
    DMTrack* track = (DMTrack*)t3dAllocateMemory(sizeof(DMTrack));

    if (track) {
        track->type = 0x4a;
        track->number = 0;
        track->tag = 0;
        track->flags = 0;
        track->shareCount = 0;
        if (definition->data) {
            track->timing.startFrame = definition->data->startFrame;
            track->timing.currentFrame = definition->data->startFrame;
            track->timing.startTime = world->time;
            track->timing.updateInterval = definition->data->updateInterval;
        } else {
            track->timing.startFrame = definition->data2->startFrame;
            track->timing.currentFrame = definition->data2->startFrame;
            track->timing.startTime = world->time;
            track->timing.updateInterval = definition->data2->updateInterval;
        }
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
