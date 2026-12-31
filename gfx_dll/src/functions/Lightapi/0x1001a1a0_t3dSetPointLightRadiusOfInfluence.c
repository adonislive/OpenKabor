/* 0x1001a1a0 t3dSetPointLightRadiusOfInfluence: sets how far a point light reaches, and works out which regions it shines in;
   nothing happens when these are fixed. Gives 0, -49858 for one that never moves or when memory is short. */
#include "Lightapi.h"

int __cdecl t3dSetPointLightRadiusOfInfluence(T3D_WORLD* world, T3D_POINTLIGHT* light, float radius)   /* 0x1001a1a0 */
{
    int result = 0;

    if (light->flags & 0x80000000) {
        result = -49858;
    } else if (!(light->flags & 0x40000000)) {
        light->radiusOfInfluence = radius;
        result = _t3dUpdateLitRegions(world, light);
    }
    return result;
}
