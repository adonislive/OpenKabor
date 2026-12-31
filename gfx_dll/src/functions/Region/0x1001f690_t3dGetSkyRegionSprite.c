/* 0x1001f690 t3dGetSkyRegionSprite: the texture of a sky region at one level of detail of an action. 0 when there is none, and for a
   region that is no sky region and for an action or a level it does not have. */
#include "Region.h"

T3D_OBJECT* __cdecl t3dGetSkyRegionSprite(T3D_REGION* region, unsigned int action, unsigned int level)   /* 0x1001f690 */
{
    SkyRegionRenderInfo* sky = (SkyRegionRenderInfo*)region->renderInfo;
    T3D_OBJECT* sprite;

    if (sky->type == 0x28 && action < sky->numActions && level < sky->actions[action].numLevelsOfDetail) {
        sprite = sky->renderInfos[sky->actions[action].levelsOfDetail[level].spriteIndex].simpleSprite;
        if (sprite && sprite->type)
            return sprite;
    }
    return 0;
}
