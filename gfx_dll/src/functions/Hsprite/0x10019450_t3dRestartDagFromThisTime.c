/* 0x10019450 t3dRestartDagFromThisTime: puts a part back to the first frame of its track, the last one if it plays backwards, and lets
   it go on from the time `now` (milliseconds). Gives 0. */
#include "Hsprite.h"

int __cdecl t3dRestartDagFromThisTime(T3D_DAG* dag, unsigned int now)   /* 0x10019450 */
{
    unsigned int frames = t3dGetTrackNumFrames(dag->track);

    dag->timing.fromFrame = 0;
    dag->timing.toFrame = 1;
    if (dag->timing.toFrame >= frames)
        dag->timing.toFrame = 0;
    dag->timing.interpolationValue = 0.0f;
    dag->timing.timeThisFrame = 0;
    dag->timing.numCycles = 0;
    dag->timing.updateTime = now;
    return 0;
}
