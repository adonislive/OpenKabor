/* 0x10019260 t3dSetDagReverse: makes a part play its track backwards (reverse 1) or forwards (0), as fast as before. Any other number
   turns it round at each call. Gives 0. */
#include "Hsprite.h"

int __cdecl t3dSetDagReverse(T3D_DAG* dag, int reverse)   /* 0x10019260 */
{
    if ((dag->timing.speed < 0.0f ? 1 : 0) ^ reverse)
        dag->timing.speed = -dag->timing.speed;
    return 0;
}
