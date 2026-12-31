/* 0x1001f4e0 t3dIsRegionFoggy: not 0 when a region is foggy; 0 for a sky region. Only the text parser can set it: a region from a binary
   world file is never foggy. Nothing else in the DLL asks for it. */
#include "Region.h"

int __cdecl t3dIsRegionFoggy(T3D_REGION* region)   /* 0x1001f4e0 */
{
    RegionRenderInfo* renderInfo = region->renderInfo;

    if (renderInfo->type != 0x25)
        return 0;
    return renderInfo->foggy;
}
