/* 0x1001f7a0 t3dGetSkyRegionEndDistance: up to which distance a sky region's level of detail is used (what is kept is the distance
   squared). 0.0 for a region that is no sky region and for an action or a level it does not have. */
#include "Region.h"

float __cdecl t3dFloatSqrt(float x);                                                /* 0x1007c220 */

float __cdecl t3dGetSkyRegionEndDistance(T3D_REGION* region, unsigned int action, unsigned int level)   /* 0x1001f7a0 */
{
    SkyRegionRenderInfo* sky = (SkyRegionRenderInfo*)region->renderInfo;

    if (sky->type != 0x28)
        return 0.0f;
    if (action >= sky->numActions)
        return 0.0f;
    if (level >= sky->actions[action].numLevelsOfDetail)
        return 0.0f;
    return t3dFloatSqrt(sky->actions[action].levelsOfDetail[level].endDistance);
}
