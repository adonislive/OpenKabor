/* 0x10024b10 t3dSetTrackDefaultSpeed: sets the speed a track starts with, below 0 for backwards. Gives 0. */
#include "Track.h"

int __cdecl t3dSetTrackDefaultSpeed(T3D_TRACKINSTANCE* track, float speed)   /* 0x10024b10 */
{
    track->timing.speed = speed;
    return 0;
}
