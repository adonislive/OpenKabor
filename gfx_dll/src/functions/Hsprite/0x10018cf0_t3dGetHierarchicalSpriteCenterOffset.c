/* 0x10018cf0 t3dGetHierarchicalSpriteCenterOffset: copies the center offset of a hierarchical sprite to `offset`. Gives 0. */
#include "Hsprite.h"

int __cdecl t3dGetHierarchicalSpriteCenterOffset(T3D_HIERARCHICALSPRITEINSTANCE* sprite, T3D_XYZ* offset)   /* 0x10018cf0 */
{
    *offset = sprite->centerOffset;
    return 0;
}
