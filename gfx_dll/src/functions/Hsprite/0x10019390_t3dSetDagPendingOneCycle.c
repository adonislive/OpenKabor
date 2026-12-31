/* 0x10019390 t3dSetDagPendingOneCycle: as t3dSetDagOneCycle 0x10019360, but for the track that the part fades to. Gives 0. */
#include "Hsprite.h"

int __cdecl t3dSetDagPendingOneCycle(T3D_DAG* dag, unsigned int oneCycle)   /* 0x10019390 */
{
    dag->pendingTiming.oneCycle = oneCycle;
    return 0;
}
