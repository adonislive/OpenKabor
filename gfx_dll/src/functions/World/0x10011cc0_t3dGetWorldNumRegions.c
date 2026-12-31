/* 0x10011cc0 t3dGetWorldNumRegions: how many regions a world has. t3dGetCompositeSpriteCurrentFrame has the same code; the linker kept
   one copy. */
#include "World.h"

unsigned int __cdecl t3dGetWorldNumRegions(T3D_WORLD* world)   /* 0x10011cc0 */
{
    return world->numRegions;
}
