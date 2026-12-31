/* 0x10024a80 t3dGetTrackDefaultInterpolate: whether a track moves smoothly from frame to frame. */
#include "Track.h"

int __cdecl t3dGetTrackDefaultInterpolate(T3D_TRACKINSTANCE* track)   /* 0x10024a80 */
{
    return track->timing.interpolate;
}
