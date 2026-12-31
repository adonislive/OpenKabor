/* 0x10019510 t3dGetDagSpeed: how fast a part plays its track: 1 is one frame each update interval; below 0 it plays backwards. */
#include "Hsprite.h"

float __cdecl t3dGetDagSpeed(T3D_DAG* dag)   /* 0x10019510 */
{
    return dag->timing.speed;
}
