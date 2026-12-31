/* 0x1001f7f0 t3dSetSkyRegionEndDistance: sets up to which distance a sky region's level of detail is used. Gives 0, or -49858 for a
   region that is no sky region and for an action or a level it does not have; the last level is refused too, as nothing comes after it. */
#include "Region.h"

int __cdecl t3dSetSkyRegionEndDistance(T3D_REGION* region, unsigned int action, unsigned int level, float distance)   /* 0x1001f7f0 */
{
    int result = 0;
    SkyRegionRenderInfo* sky = (SkyRegionRenderInfo*)region->renderInfo;

    if (sky->type != 0x28)
        result = -49858;
    else if (action >= sky->numActions)
        result = -49858;
    else if (level >= sky->actions[action].numLevelsOfDetail - 1)
        result = -49858;
    else
        sky->actions[action].levelsOfDetail[level].endDistance = distance * distance;
    return result;
}
