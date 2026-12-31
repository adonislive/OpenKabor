/* 0x10015200 s3dGetDMTrackUpdateInterval: how many milliseconds a frame lasts at speed 1. s3dGetDMRGBTrackUpdateInterval has the same
   code; the linker kept one copy. */
#include "Dmsprite.h"

unsigned int __cdecl s3dGetDMTrackUpdateInterval(DMTrack* track)   /* 0x10015200 */
{
    return track->timing.updateInterval;
}
