/* 0x1001f850 t3dGetSkyRegionNumLevelsOfDetail: how many levels of detail an action of a sky region has. 0 for a region that is no sky
   region and for an action it does not have. */
#include "Region.h"

unsigned int __cdecl t3dGetSkyRegionNumLevelsOfDetail(T3D_REGION* region, unsigned int action)   /* 0x1001f850 */
{
    SkyRegionRenderInfo* sky = (SkyRegionRenderInfo*)region->renderInfo;

    if (sky->type != 0x28)
        return 0;
    if (action >= sky->numActions)
        return 0;
    return sky->actions[action].numLevelsOfDetail;
}
