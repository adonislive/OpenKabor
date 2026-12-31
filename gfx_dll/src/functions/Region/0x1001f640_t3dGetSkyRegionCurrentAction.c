/* 0x1001f640 t3dGetSkyRegionCurrentAction: the number of a sky region's current action, from 0; 0 also for another region. */
#include "Region.h"

unsigned int __cdecl t3dGetSkyRegionCurrentAction(T3D_REGION* region)   /* 0x1001f640 */
{
    SkyRegionRenderInfo* sky = (SkyRegionRenderInfo*)region->renderInfo;

    if (sky->type != 0x28)
        return 0;
    return sky->currentAction;
}
