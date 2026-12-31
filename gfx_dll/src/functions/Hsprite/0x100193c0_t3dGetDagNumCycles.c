/* 0x100193c0 t3dGetDagNumCycles: how many times a part has played its track through. During a fade this is the track it comes from; that
   one stands still then, and the number is worked out in a copy as if it had gone on until now. */
#include "Hsprite.h"

unsigned int __cdecl t3dGetDagNumCycles(T3D_WORLD* world, T3D_DAG* dag)   /* 0x100193c0 */
{
    T3D_TRACKTIMING timing;

    if (!dag->pendingTrack)
        return dag->timing.numCycles;
    timing = dag->timing;
    _t3dUpdateTrackFrame(dag->track, &timing, world->time);
    return timing.numCycles;
}
