/* 0x1001fa50 t3dSetSkyRegionAmbientScaler: sets how much of the ambient light a sky region takes at one level of detail of an action
   (1.0: all of it). Gives 0, or -49858 for a region that is no sky region and for an action or a level it does not have. */
#include "Region.h"

int __cdecl t3dSetSkyRegionAmbientScaler(T3D_REGION* region, unsigned int action, unsigned int level, float scaler)   /* 0x1001fa50 */
{
    int result = 0;
    SkyRegionRenderInfo* sky = (SkyRegionRenderInfo*)region->renderInfo;

    if (sky->type != 0x28)
        result = -49858;
    else if (action >= sky->numActions)
        result = -49858;
    else if (level >= sky->actions[action].numLevelsOfDetail)
        result = -49858;
    else
        sky->renderInfos[sky->actions[action].levelsOfDetail[level].spriteIndex].ambientScaler = scaler;
    return result;
}
