/* 0x100192f0 t3dSetDagInterpolate: sets whether a part moves smoothly from frame to frame (1) or jumps (0); only the lowest bit counts.
   Gives 0. */
#include "Hsprite.h"

int __cdecl t3dSetDagInterpolate(T3D_DAG* dag, unsigned int interpolate)   /* 0x100192f0 */
{
    dag->timing.interpolate = interpolate;
    return 0;
}
