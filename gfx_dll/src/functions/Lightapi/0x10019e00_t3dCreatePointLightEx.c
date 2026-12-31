/* 0x10019e00 t3dCreatePointLightEx: puts a light into the world at a place, reaching as far as radius; addToRegions 1: also into the
   lists of the regions it reaches. Gives 0 only when one of those lists can't grow because memory is short (t3dReallocateMemory
   0x10081280). Then light keeps one user too many, and the regions that had the new point light already still point to it, though it is
   freed: the DLL's own mistakes. */
#include "Lightapi.h"

T3D_POINTLIGHT* __cdecl t3dCreatePointLightEx(T3D_WORLD* world, T3D_LIGHTINSTANCE* light, T3D_XYZ* position, float radius, int addToRegions)   /* 0x10019e00 */
{
    T3D_POINTLIGHT* point = (T3D_POINTLIGHT*)t3dAllocateMemory(sizeof(T3D_POINTLIGHT));

    if (point) {
        point->type = 0x1e;
        point->tag = 0;
        point->flags = 0;
        point->light = light;
        point->position = *position;
        point->radiusOfInfluence = radius;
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
            light->shareCount++;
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
