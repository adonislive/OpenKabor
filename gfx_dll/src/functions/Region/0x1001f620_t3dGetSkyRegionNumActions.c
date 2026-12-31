/* 0x1001f620 t3dGetSkyRegionNumActions: how many actions a sky region has; 0 for another region. */
#include "Region.h"

unsigned int __cdecl t3dGetSkyRegionNumActions(T3D_REGION* region)   /* 0x1001f620 */
{
    SkyRegionRenderInfo* sky = (SkyRegionRenderInfo*)region->renderInfo;

    if (sky->type != 0x28)
        return 0;
    return sky->numActions;
}
