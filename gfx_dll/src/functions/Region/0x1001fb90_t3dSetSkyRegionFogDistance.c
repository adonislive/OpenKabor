/* 0x1001fb90 t3dSetSkyRegionFogDistance: sets a sky region's fog distance. Gives 0, or -49858 for another region. */
#include "Region.h"

int __cdecl t3dSetSkyRegionFogDistance(T3D_REGION* region, float distance)   /* 0x1001fb90 */
{
    int result = 0;
    SkyRegionRenderInfo* sky = (SkyRegionRenderInfo*)region->renderInfo;

    if (sky->type != 0x28)
        result = -49858;
    else
        sky->fogDistance = distance;
    return result;
}
