/* 0x10019350 t3dGetDagOneCycle: whether a part plays its track once and stays on its last frame (1) or begins again (0). */
#include "Hsprite.h"

unsigned int __cdecl t3dGetDagOneCycle(T3D_DAG* dag)   /* 0x10019350 */
{
    return dag->timing.oneCycle;
}
