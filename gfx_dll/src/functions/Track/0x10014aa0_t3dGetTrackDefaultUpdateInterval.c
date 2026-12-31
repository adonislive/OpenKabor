/* 0x10014aa0 t3dGetTrackDefaultUpdateInterval: how long a frame lasts at first, in milliseconds. s3dGetDMRGBTrackNumCycles has the same
   code; the linker kept one copy. */
#include "Track.h"

int __cdecl t3dGetTrackDefaultUpdateInterval(T3D_TRACKINSTANCE* track)   /* 0x10014aa0 */
{
    return track->timing.updateInterval;
}
