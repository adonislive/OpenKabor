/* 0x1001f8d0 t3dSetSkyRegionRenderMethod: sets how a sky region is to be drawn at one level of detail of an action (the bits: Renderinfo.h).
   0x80000000 and a number is a method of the user's own. Gives 0, or -49858 for a region that is no sky region and for an action or a
   level it does not have. */
#include "Region.h"

int __cdecl t3dSetSkyRegionRenderMethod(T3D_REGION* region, unsigned int action, unsigned int level, int method)   /* 0x1001f8d0 */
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
        sky->renderInfos[sky->actions[action].levelsOfDetail[level].spriteIndex].renderMethod = method;
    return result;
}
