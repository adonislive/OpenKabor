/* 0x1001f930 t3dGetSkyRegionConstantIntensity: how strong the light is that a sky region has of its own, at one level of detail of an
   action (1.0: full light). 0.0 for a region that is no sky region and for an action or a level it does not have. */
#include "Region.h"

float __cdecl t3dGetSkyRegionConstantIntensity(T3D_REGION* region, unsigned int action, unsigned int level)   /* 0x1001f930 */
{
    SkyRegionRenderInfo* sky = (SkyRegionRenderInfo*)region->renderInfo;

    if (sky->type != 0x28)
        return 0.0f;
    if (action >= sky->numActions)
        return 0.0f;
    if (level >= sky->actions[action].numLevelsOfDetail)
        return 0.0f;
    return sky->renderInfos[sky->actions[action].levelsOfDetail[level].spriteIndex].constantIntensity;
}
