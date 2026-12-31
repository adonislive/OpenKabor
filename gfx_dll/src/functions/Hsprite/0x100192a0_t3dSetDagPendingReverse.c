/* 0x100192a0 t3dSetDagPendingReverse: as t3dSetDagReverse 0x10019260, but for the track that the part fades to. Gives 0. */
#include "Hsprite.h"

int __cdecl t3dSetDagPendingReverse(T3D_DAG* dag, int reverse)   /* 0x100192a0 */
{
    if ((dag->pendingTiming.speed < 0.0f ? 1 : 0) ^ reverse)
        dag->pendingTiming.speed = -dag->pendingTiming.speed;
    return 0;
}
