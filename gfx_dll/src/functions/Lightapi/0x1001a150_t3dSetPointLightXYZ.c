/* 0x1001a150 t3dSetPointLightXYZ: moves a point light, and works out which regions it shines in, unless they are fixed. Gives 0, -49858
   for one that never moves or when memory is short. */
#include "Lightapi.h"

int __cdecl t3dSetPointLightXYZ(T3D_WORLD* world, T3D_POINTLIGHT* light, T3D_XYZ* position)   /* 0x1001a150 */
{
    int result = 0;

    if (light->flags & 0x80000000) {
        result = -49858;
    } else {
        light->position = *position;
        if (!(light->flags & 0x40000000))
            result = _t3dUpdateLitRegions(world, light);
    }
    return result;
}
