/* 0x10024ac0 t3dSetTrackDefaultOneCycle: sets whether a track plays once and stays on its last frame. Gives 0. */
#include "Track.h"

int __cdecl t3dSetTrackDefaultOneCycle(T3D_TRACKINSTANCE* track, int oneCycle)   /* 0x10024ac0 */
{
    track->timing.oneCycle = oneCycle;
    return 0;
}
