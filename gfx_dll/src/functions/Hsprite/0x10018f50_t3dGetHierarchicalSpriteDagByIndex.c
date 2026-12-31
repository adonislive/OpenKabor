/* 0x10018f50 t3dGetHierarchicalSpriteDagByIndex: one part (from 0) of a hierarchical sprite, or 0 when there is no such part. */
#include "Hsprite.h"

T3D_DAG* __cdecl t3dGetHierarchicalSpriteDagByIndex(T3D_HIERARCHICALSPRITEINSTANCE* sprite, unsigned int index)   /* 0x10018f50 */
{
    if (index < sprite->numDags)
        return &sprite->dags[index];
    return 0;
}
