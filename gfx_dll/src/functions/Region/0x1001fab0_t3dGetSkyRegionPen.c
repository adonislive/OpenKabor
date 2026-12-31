/* 0x1001fab0 t3dGetSkyRegionPen: a sky region's pen, the number of a color in a palette, at one level of detail of an action. 0 for a
   region that is no sky region and for an action or a level it does not have. */
#include "Region.h"

unsigned char __cdecl t3dGetSkyRegionPen(T3D_REGION* region, unsigned int action, unsigned int level)   /* 0x1001fab0 */
{
    SkyRegionRenderInfo* sky = (SkyRegionRenderInfo*)region->renderInfo;
    unsigned char pen;

    if (sky->type != 0x28)
        pen = 0;
    else if (action >= sky->numActions)
        pen = 0;
    else if (level >= sky->actions[action].numLevelsOfDetail)
        pen = 0;
    else
        pen = sky->renderInfos[sky->actions[action].levelsOfDetail[level].spriteIndex].pen;
    return pen;
}
