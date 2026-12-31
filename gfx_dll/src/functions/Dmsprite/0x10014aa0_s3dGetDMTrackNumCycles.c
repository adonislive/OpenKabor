/* 0x10014aa0 s3dGetDMTrackNumCycles: how many cycles it has played. s3dGetDMRGBTrackNumCycles has the same code; the linker kept one copy. */
#include "Dmsprite.h"

int __cdecl s3dGetDMTrackNumCycles(DMTrack* track)   /* 0x10014aa0 */
{
    return track->timing.numCycles;
}
