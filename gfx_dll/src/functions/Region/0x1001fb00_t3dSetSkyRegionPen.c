/* 0x1001fb00 t3dSetSkyRegionPen: gives a sky region another pen, the number of a color in a palette, at one level of detail of an action.
   Gives 0, or -49858 for a region that is no sky region and for an action or a level it does not have. */
#include "Region.h"

int __cdecl t3dSetSkyRegionPen(T3D_REGION* region, unsigned int action, unsigned int level, unsigned char pen)   /* 0x1001fb00 */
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
        sky->renderInfos[sky->actions[action].levelsOfDetail[level].spriteIndex].pen = pen;
    return result;
}
