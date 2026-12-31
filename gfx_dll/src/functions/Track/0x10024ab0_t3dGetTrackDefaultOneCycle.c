/* 0x10024ab0 t3dGetTrackDefaultOneCycle: whether a track plays once and stays on its last frame. */
#include "Track.h"

int __cdecl t3dGetTrackDefaultOneCycle(T3D_TRACKINSTANCE* track)   /* 0x10024ab0 */
{
    return track->timing.oneCycle;
}
