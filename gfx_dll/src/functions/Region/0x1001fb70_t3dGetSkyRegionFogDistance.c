/* 0x1001fb70 t3dGetSkyRegionFogDistance: a sky region's fog distance, as the text world file gave it or t3dSetSkyRegionFogDistance
   0x1001fb90 set it; 0.0 for another region. Nothing else in the DLL reads it. */
#include "Region.h"

float __cdecl t3dGetSkyRegionFogDistance(T3D_REGION* region)   /* 0x1001fb70 */
{
    SkyRegionRenderInfo* sky = (SkyRegionRenderInfo*)region->renderInfo;

    if (sky->type != 0x28)
        return 0.0f;
    return sky->fogDistance;
}
