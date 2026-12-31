/* 0x10019410 t3dGetDagPendingNumCycles: how many times the track that a part fades to has been played through by now, worked out in a
   copy. It crashes when there is no such track (t3dDagHasPendingTrack 0x100191d0). */
#include "Hsprite.h"

unsigned int __cdecl t3dGetDagPendingNumCycles(T3D_WORLD* world, T3D_DAG* dag)   /* 0x10019410 */
{
    T3D_TRACKTIMING timing;

    timing = dag->pendingTiming;
    _t3dUpdateTrackFrame(dag->pendingTrack, &timing, world->time);
    return timing.numCycles;
}
