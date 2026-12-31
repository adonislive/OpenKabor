/* 0x10024980 t3dGetTrackDefaultToFrame: the frame a track goes to first. */
#include "Track.h"

unsigned int __cdecl t3dGetTrackDefaultToFrame(T3D_TRACKINSTANCE* track)   /* 0x10024980 */
{
    return track->timing.toFrame;
}
