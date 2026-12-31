/* 0x100191e0 t3dGetDagNumInSubDagList: how many parts hang on a part, without those that hang on them in turn. */
#include "Hsprite.h"

unsigned int __cdecl t3dGetDagNumInSubDagList(T3D_DAG* dag)   /* 0x100191e0 */
{
    return dag->numSubDags;
}
