/* 0x100249f0 t3dSetTrackDefaultfInterpolationValue: sets how far between its two frames a track starts, 0 to 1. Gives 0, -49858 for
   another value. */
#include "Track.h"

int __cdecl t3dSetTrackDefaultfInterpolationValue(T3D_TRACKINSTANCE* track, float value)   /* 0x100249f0 */
{
    if (value > 1.0f || value < 0.0f)
        return -49858;
    track->timing.interpolationValue = value;
    return 0;
}
