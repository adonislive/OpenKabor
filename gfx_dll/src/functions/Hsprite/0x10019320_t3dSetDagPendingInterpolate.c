/* 0x10019320 t3dSetDagPendingInterpolate: as t3dSetDagInterpolate 0x100192f0, but for the track that the part fades to. Gives 0. */
#include "Hsprite.h"

int __cdecl t3dSetDagPendingInterpolate(T3D_DAG* dag, unsigned int interpolate)   /* 0x10019320 */
{
    dag->pendingTiming.interpolate = interpolate;
    return 0;
}
