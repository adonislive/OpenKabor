/* 0x1000af50 t3dGetDagTrack: the track that a part plays; during a fade, the one it comes from. t3dGet3DSpriteCollisionVolume has the
   same code; the linker kept one copy. */
#include "Hsprite.h"

T3D_TRACKINSTANCE* __cdecl t3dGetDagTrack(T3D_DAG* dag)   /* 0x1000af50 */
{
    return dag->track;
}
