/* 0x100151d0 s3dResetDMTrackTiming: starts a track again at the time `now`, to play `cycles` times at `speed`. The frame it shows
   changes only at its next update. Gives 0. s3dResetDMRGBTrackTiming has the same code; the linker kept one copy. */
#include "Dmsprite.h"

int __cdecl s3dResetDMTrackTiming(DMTrack* track, unsigned int now, int cycles, float speed)   /* 0x100151d0 */
{
    track->timing.numCycles = 0;
    track->timing.numCyclesToPlay = cycles;
    track->timing.donePlaying = 0;
    track->timing.startTime = now;
    track->timing.playSpeed = speed;
    return 0;
}
