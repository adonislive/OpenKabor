/* 0x10024a90 t3dSetTrackDefaultInterpolate: sets whether a track moves smoothly from frame to frame. Gives 0. */
#include "Track.h"

int __cdecl t3dSetTrackDefaultInterpolate(T3D_TRACKINSTANCE* track, int interpolate)   /* 0x10024a90 */
{
    track->timing.interpolate = interpolate;
    return 0;
}
