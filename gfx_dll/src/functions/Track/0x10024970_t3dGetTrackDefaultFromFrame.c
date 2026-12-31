/* 0x10024970 t3dGetTrackDefaultFromFrame: the frame a track starts with. */
#include "Track.h"

unsigned int __cdecl t3dGetTrackDefaultFromFrame(T3D_TRACKINSTANCE* track)   /* 0x10024970 */
{
    return track->timing.fromFrame;
}
