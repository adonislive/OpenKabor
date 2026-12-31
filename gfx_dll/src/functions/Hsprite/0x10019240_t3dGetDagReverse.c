/* 0x10019240 t3dGetDagReverse: 1 when a part plays its track backwards (its speed is below 0), else 0. */
#include "Hsprite.h"

int __cdecl t3dGetDagReverse(T3D_DAG* dag)   /* 0x10019240 */
{
    if (dag->timing.speed < 0.0f)
        return 1;
    return 0;
}
