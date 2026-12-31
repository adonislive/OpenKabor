/* 0x1000d1b0 t3dGetDagDynamic: whether a part is dynamic (not 0): then its frame does not come from its track, but from the caller
   (t3dSetCurrentDagFrameTransformation 0x10019000). t3dGetActorCurrentAction has the same code; the linker kept one copy. */
#include "Hsprite.h"

int __cdecl t3dGetDagDynamic(T3D_DAG* dag)   /* 0x1000d1b0 */
{
    return dag->dynamic;
}
