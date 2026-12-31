/* 0x1001f660 t3dSetSkyRegionCurrentAction: makes another of a sky region's actions the current one. Gives 0, or -49858 for a region that
   is no sky region and for an action it does not have. */
#include "Region.h"

int __cdecl t3dSetSkyRegionCurrentAction(T3D_REGION* region, unsigned int action)   /* 0x1001f660 */
{
    int result = 0;
    SkyRegionRenderInfo* sky = (SkyRegionRenderInfo*)region->renderInfo;

    if (sky->type != 0x28)
        result = -49858;
    else if (action >= sky->numActions)
        result = -49858;
    else
        sky->currentAction = action;
    return result;
}
