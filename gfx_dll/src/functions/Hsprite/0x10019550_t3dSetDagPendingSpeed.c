/* 0x10019550 t3dSetDagPendingSpeed: as t3dSetDagSpeed 0x10019520, but for the track that the part fades to. Gives 0. */
#include "Hsprite.h"

int __cdecl t3dSetDagPendingSpeed(T3D_DAG* dag, float speed)   /* 0x10019550 */
{
    dag->pendingTiming.speed = speed;
    if (dag->pendingTrack)
        dag->pendingTiming.speed = speed * dag->pendingTrack->timing.speed;
    return 0;
}
