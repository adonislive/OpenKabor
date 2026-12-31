/* 0x10019210 t3dGetDagUpdateInterval: how long a part shows a frame of its track at speed 1, in milliseconds. */
#include "Hsprite.h"

int __cdecl t3dGetDagUpdateInterval(T3D_DAG* dag)   /* 0x10019210 */
{
    return dag->timing.updateInterval;
}
