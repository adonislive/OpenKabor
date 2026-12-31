/* 0x100182d0 _t3dSetBackPointers: tells a part, and all that hang on it, what they hang on and which sprite they belong to. A
   hierarchical sprite on a part gets what that part hangs on as its parentDag. */
#include "Hsprite.h"

void __cdecl _t3dSetBackPointers(T3D_HIERARCHICALSPRITEINSTANCE* sprite, T3D_DAG* dag, T3D_DAG* parent)   /* 0x100182d0 */
{
    unsigned int i;

    if (dag->sprite->type == 0x14)
        ((T3D_HIERARCHICALSPRITEINSTANCE*)dag->sprite)->parentDag = parent;
    dag->parent = parent;
    dag->hierarchicalSprite = sprite;
    for (i = 0; i < dag->numSubDags; i++)
        _t3dSetBackPointers(sprite, dag->subDagList[i], dag);
}
