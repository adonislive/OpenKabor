/* 0x10024a30 t3dGetTrackDefaultReverse: 1 when the speed is below 0, else 0. */
#include "Track.h"

int __cdecl t3dGetTrackDefaultReverse(T3D_TRACKINSTANCE* track)   /* 0x10024a30 */
{
    if (track->timing.speed < 0.0f)
        return 1;
    return 0;
}
