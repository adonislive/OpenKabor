/* 0x100191f0 t3dGetDagSubDagList: the list of the parts that hang on a part (t3dGetDagNumInSubDagList 0x100191e0) itself, not a copy; 0
   for none. */
#include "Hsprite.h"

T3D_DAG** __cdecl t3dGetDagSubDagList(T3D_DAG* dag)   /* 0x100191f0 */
{
    return dag->subDagList;
}
