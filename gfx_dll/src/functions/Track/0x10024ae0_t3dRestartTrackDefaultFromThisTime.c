/* 0x10024ae0 t3dRestartTrackDefaultFromThisTime: puts a track back to its first frame, from the time given on. Gives 0.
   The DLL's own mistake: the frame it goes to becomes 1 also when the definition has only one frame, 0. A part that takes the track then
   (t3dSetDagTrack 0x100190b0) and moves smoothly is mixed with what stands behind the frames until the first interval is over.
   t3dRestartDagFromThisTime 0x10019450 tests for that. Neither the DLL nor eqgame calls this function. */
#include "Track.h"

int __cdecl t3dRestartTrackDefaultFromThisTime(T3D_TRACKINSTANCE* track, unsigned int time)   /* 0x10024ae0 */
{
    track->timing.fromFrame = 0;
    track->timing.toFrame = 1;
    track->timing.interpolationValue = 0.0f;
    track->timing.timeThisFrame = 0;
    track->timing.numCycles = 0;
    track->timing.updateTime = time;
    return 0;
}
