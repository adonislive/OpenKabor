/* 0x10019df0 t3dSetTrackDefaultUpdateInterval: sets how long a frame lasts at first, in milliseconds. Gives 0. t3dSetLightSkipFrames
   has the same code; the linker kept one copy. */
#include "Track.h"

int __cdecl t3dSetTrackDefaultUpdateInterval(T3D_TRACKINSTANCE* track, int interval)   /* 0x10019df0 */
{
    track->timing.updateInterval = interval;
    return 0;
}
