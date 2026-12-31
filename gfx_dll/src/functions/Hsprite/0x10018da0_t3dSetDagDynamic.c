/* 0x10018da0 t3dSetDagDynamic: sets whether a part is dynamic (not 0): then its frame does not come from its track, but from the caller
   (t3dSetCurrentDagFrameTransformation 0x10019000). Gives 0. The DLL exports the same code as t3dSetHierarchicalSpritePalette too. */
#include "Hsprite.h"

int __cdecl t3dSetDagDynamic(T3D_DAG* dag, int dynamic)   /* 0x10018da0 */
{
    dag->dynamic = dynamic;
    return 0;
}
