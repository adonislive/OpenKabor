/* 0x1001f990 t3dSetSkyRegionConstantIntensity: sets how strong the light is that a sky region has of its own, at one level of detail of
   an action (1.0: full light). Gives 0, or -49858 for a region that is no sky region and for an action or a level it does not have. */
#include "Region.h"

int __cdecl t3dSetSkyRegionConstantIntensity(T3D_REGION* region, unsigned int action, unsigned int level, float intensity)   /* 0x1001f990 */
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
        sky->renderInfos[sky->actions[action].levelsOfDetail[level].spriteIndex].constantIntensity = intensity;
    return result;
}
