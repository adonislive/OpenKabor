/* 0x100191d0 t3dDagHasPendingTrack: 1 while a part is fading to another track, also when the time for that is over but the sprite was
   not updated since; else 0. */
#include "Hsprite.h"

int __cdecl t3dDagHasPendingTrack(T3D_DAG* dag)   /* 0x100191d0 */
{
    return dag->pendingTrack != 0;
}
