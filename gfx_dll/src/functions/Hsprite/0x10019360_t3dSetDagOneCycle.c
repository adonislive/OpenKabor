/* 0x10019360 t3dSetDagOneCycle: sets whether a part plays its track once and stays on its last frame (1) or begins again (0); only the
   lowest bit counts. Gives 0. */
#include "Hsprite.h"

int __cdecl t3dSetDagOneCycle(T3D_DAG* dag, unsigned int oneCycle)   /* 0x10019360 */
{
    dag->timing.oneCycle = oneCycle;
    return 0;
}
