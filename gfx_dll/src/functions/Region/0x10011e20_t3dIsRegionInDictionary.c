/* 0x10011e20 t3dIsRegionInDictionary: 1 when a region's tag is in the world's dictionary, else 0. t3dIsCompositeSpriteInDictionary has
   the same code; the linker kept one copy. */
#include "Region.h"

int __cdecl t3dIsRegionInDictionary(T3D_REGION* region)   /* 0x10011e20 */
{
    return region->flags & 1;
}
