/* 0x1001f9f0 t3dGetSkyRegionAmbientScaler: how much of the ambient light a sky region takes at one level of detail of an action (1.0: all
   of it). 0.0 for a region that is no sky region and for an action or a level it does not have. */
#include "Region.h"

float __cdecl t3dGetSkyRegionAmbientScaler(T3D_REGION* region, unsigned int action, unsigned int level)   /* 0x1001f9f0 */
{
    SkyRegionRenderInfo* sky = (SkyRegionRenderInfo*)region->renderInfo;

    if (sky->type != 0x28)
        return 0.0f;
    if (action >= sky->numActions)
        return 0.0f;
    if (level >= sky->actions[action].numLevelsOfDetail)
        return 0.0f;
    return sky->renderInfos[sky->actions[action].levelsOfDetail[level].spriteIndex].ambientScaler;
}
