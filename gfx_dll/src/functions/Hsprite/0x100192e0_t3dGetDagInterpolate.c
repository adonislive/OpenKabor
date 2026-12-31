/* 0x100192e0 t3dGetDagInterpolate: whether a part moves smoothly from frame to frame (1) or jumps (0). */
#include "Hsprite.h"

unsigned int __cdecl t3dGetDagInterpolate(T3D_DAG* dag)   /* 0x100192e0 */
{
    return dag->timing.interpolate;
}
