/* 0x1001f880 t3dGetSkyRegionRenderMethod: how a sky region is drawn at one level of detail of an action (the bits: Renderinfo.h).
   0 for a region that is no sky region and for an action or a level it does not have. */
#include "Region.h"

int __cdecl t3dGetSkyRegionRenderMethod(T3D_REGION* region, unsigned int action, unsigned int level)   /* 0x1001f880 */
{
    SkyRegionRenderInfo* sky = (SkyRegionRenderInfo*)region->renderInfo;
    int method;

    if (sky->type != 0x28)
        method = 0;
    else if (action >= sky->numActions)
        method = 0;
    else if (level >= sky->actions[action].numLevelsOfDetail)
        method = 0;
    else
        method = sky->renderInfos[sky->actions[action].levelsOfDetail[level].spriteIndex].renderMethod;
    return method;
}
