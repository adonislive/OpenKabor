/* 0x1000d220 t3dGetTrackDefaultfInterpolationValue: how far between its two frames a track starts, 0 to 1. t3dGetActorHeading has the
   same code; the linker kept one copy. */
#include "Track.h"

float __cdecl t3dGetTrackDefaultfInterpolationValue(T3D_TRACKINSTANCE* track)   /* 0x1000d220 */
{
    return track->timing.interpolationValue;
}
