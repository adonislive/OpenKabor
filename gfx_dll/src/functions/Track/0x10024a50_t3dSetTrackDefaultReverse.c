/* 0x10024a50 t3dSetTrackDefaultReverse: turns the sign of the speed when reverse (1 or 0) asks for the other one. Gives 0. */
#include "Track.h"

int __cdecl t3dSetTrackDefaultReverse(T3D_TRACKINSTANCE* track, int reverse)   /* 0x10024a50 */
{
    if ((track->timing.speed < 0.0f ? 1 : 0) ^ reverse)
        track->timing.speed = -track->timing.speed;
    return 0;
}
