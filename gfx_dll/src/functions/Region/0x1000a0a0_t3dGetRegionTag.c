/* 0x1000a0a0 t3dGetRegionTag: copies a region's tag to tag, or an empty string when it has none. How much room tag has is not asked: it
   takes t3dGetRegionTagLength 0x100229c0 + 1 bytes. Gives 0. t3dGet3DSpriteDefinitionTag has the same code; the linker kept one copy. */
#include "Region.h"

#include <string.h>

int __cdecl t3dGetRegionTag(T3D_REGION* region, char* tag)   /* 0x1000a0a0 */
{
    if (!region->tag) {
        *tag = 0;
        return 0;
    }
    strcpy(tag, region->tag);
    return 0;
}
