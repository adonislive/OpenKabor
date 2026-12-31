/* 0x10019f00 t3dDuplicatePointLightEx: a copy of a point light at another place, without a tag, bound to nothing; addToRegions 1: also in
   the lists of the regions it reaches. Gives 0 only when one of those lists can't grow because memory is short, with the same two
   mistakes as in t3dCreatePointLightEx 0x10019e00. */
#include "Lightapi.h"

T3D_POINTLIGHT* __cdecl t3dDuplicatePointLightEx(T3D_WORLD* world, T3D_POINTLIGHT* original, T3D_XYZ* position, int addToRegions)   /* 0x10019f00 */
{
    T3D_POINTLIGHT* point = (T3D_POINTLIGHT*)t3dAllocateMemory(sizeof(T3D_POINTLIGHT));

    if (point) {
        *point = *original;
        point->tag = 0;
        point->flags = 0;
        point->position = *position;
        point->actorNumber = -1;
        point->boundActor = 0;
        point->boundDMSprite = 0;
        point->boundDag = 0;
        point->maxRegions = 3;
        point->numRegions = 0;
        point->regionNumbers = (unsigned int*)t3dAllocateMemory(3 * sizeof(unsigned int));
        if (!point->regionNumbers) {
            t3dFreeMemory(point);
            point = 0;
        } else if (_t3dAddItemToList(world, point)) {
            t3dFreeMemory(point->regionNumbers);
            t3dFreeMemory(point);
            point = 0;
        } else {
            point->light->shareCount++;
            if (addToRegions == 1) {
                if (_t3dUpdateLitRegions(world, point)) {
                    _t3dRemoveItemFromList(world, point);
                    t3dFreeMemory(point->regionNumbers);
                    t3dFreeMemory(point);
                    point = 0;
                }
            }
        }
    }
    return point;
}
