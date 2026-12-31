/* 0x10019220 t3dSetDagUpdateInterval: sets how long a part shows a frame of its track at speed 1, in milliseconds; with 0 or less it
   stands still. Gives 0. */
#include "Hsprite.h"

int __cdecl t3dSetDagUpdateInterval(T3D_DAG* dag, int interval)   /* 0x10019220 */
{
    dag->timing.updateInterval = interval;
    return 0;
}
