/* 0x10018da0 t3dSetHierarchicalSpritePalette: gives a hierarchical sprite a palette, or none (0). Nothing in the DLL draws with it, and
   it does not count as a user of it. Gives 0. t3dSetDagDynamic has the same code; the linker kept one copy. */
#include "Hsprite.h"

int __cdecl t3dSetHierarchicalSpritePalette(T3D_HIERARCHICALSPRITEINSTANCE* sprite, void* palette)   /* 0x10018da0 */
{
    sprite->palette = palette;
    return 0;
}
