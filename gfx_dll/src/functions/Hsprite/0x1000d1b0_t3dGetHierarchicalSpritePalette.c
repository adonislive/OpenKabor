/* 0x1000d1b0 t3dGetHierarchicalSpritePalette: the palette of a hierarchical sprite, or 0. Nothing in the DLL draws with it.
   t3dGetActorCurrentAction has the same code; the linker kept one copy. */
#include "Hsprite.h"

void* __cdecl t3dGetHierarchicalSpritePalette(T3D_HIERARCHICALSPRITEINSTANCE* sprite)   /* 0x1000d1b0 */
{
    return sprite->palette;
}
