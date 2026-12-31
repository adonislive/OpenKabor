/* 0x100229c0 t3dGetRegionTagLength: how many characters a region's tag has, without the 0 at its end; 0 when it has none.
   t3dGetSimpleSpriteDefinitionTagLength has the same code; the linker kept one copy. */
#include "Region.h"

#include <string.h>

unsigned int __cdecl t3dGetRegionTagLength(T3D_REGION* region)   /* 0x100229c0 */
{
    if (!region->tag)
        return 0;
    return strlen(region->tag);
}
