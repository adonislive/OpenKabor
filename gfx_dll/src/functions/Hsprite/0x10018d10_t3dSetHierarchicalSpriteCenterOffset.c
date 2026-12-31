/* 0x10018d10 t3dSetHierarchicalSpriteCenterOffset: sets the center offset of a hierarchical sprite: how far its middle is from the place
   of its actor, or of the part it is on. Gives 0. */
#include "Hsprite.h"

int __cdecl t3dSetHierarchicalSpriteCenterOffset(T3D_HIERARCHICALSPRITEINSTANCE* sprite, const T3D_XYZ* offset)   /* 0x10018d10 */
{
    sprite->centerOffset = *offset;
    return 0;
}
