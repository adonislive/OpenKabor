/* 0x100151d0 s3dResetDMRGBTrackTiming: starts a track again at the time `now`, to play `cycles` times at `speed`. The frame it shows
   changes only at its next update. Gives 0. The DLL exports the same code as s3dResetDMTrackTiming too. */
#include "Dmsprite.h"

int __cdecl s3dResetDMRGBTrackTiming(DMRGBTrack* track, unsigned int now, int cycles, float speed)   /* 0x100151d0 */
{
    track->timing.numCycles = 0;
    track->timing.numCyclesToPlay = cycles;
    track->timing.donePlaying = 0;
    track->timing.startTime = now;
    track->timing.playSpeed = speed;
    return 0;
}
