/* 0x100194a0 t3dSetDagToThisFrameAndTime: puts a part at one frame of its track, from 0, counted from the end if it plays backwards, and
   lets it go on from the time `now` (milliseconds). Gives 0, or -49858 when there is no such frame. */
#include "Hsprite.h"

int __cdecl t3dSetDagToThisFrameAndTime(T3D_DAG* dag, unsigned int frame, unsigned int now)   /* 0x100194a0 */
{
    unsigned int frames = t3dGetTrackNumFrames(dag->track);

    if (frame < frames) {
        dag->timing.fromFrame = frame;
        dag->timing.toFrame = frame + 1;
        if (dag->timing.toFrame >= frames)
            dag->timing.toFrame = 0;
        dag->timing.interpolationValue = 0.0f;
        dag->timing.timeThisFrame = 0;
        dag->timing.numCycles = 0;
        dag->timing.updateTime = now;
        return 0;
    }
    return -49858;
}
