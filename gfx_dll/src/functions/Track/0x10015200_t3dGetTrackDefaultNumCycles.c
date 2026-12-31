/* 0x10015200 t3dGetTrackDefaultNumCycles: the number of cycles a track counts as done when it starts. s3dGetDMRGBTrackUpdateInterval
   has the same code; the linker kept one copy. */
#include "Track.h"

unsigned int __cdecl t3dGetTrackDefaultNumCycles(T3D_TRACKINSTANCE* track)   /* 0x10015200 */
{
    return track->timing.numCycles;
}
