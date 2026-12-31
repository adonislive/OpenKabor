/* 0x10014b10 t3dGetTrackDefaultTimeThisFrame: how long a track has been in its first frame when it starts. s3dGetDMSpriteDMRGBTrack has
   the same code; the linker kept one copy. */
#include "Track.h"

int __cdecl t3dGetTrackDefaultTimeThisFrame(T3D_TRACKINSTANCE* track)   /* 0x10014b10 */
{
    return track->timing.timeThisFrame;
}
