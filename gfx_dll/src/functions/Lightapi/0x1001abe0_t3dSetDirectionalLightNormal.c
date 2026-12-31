/* 0x1001abe0 t3dSetDirectionalLightNormal: sets the direction a directional light shines in. Gives 0, -49858 for one that never moves. */
#include "Lightapi.h"

int __cdecl t3dSetDirectionalLightNormal(DirectionalLight* light, T3D_XYZ* normal)   /* 0x1001abe0 */
{
    int result = 0;

    if (light->flags & 0x80000000)
        result = -49858;
    else
        light->normal = *normal;
    return result;
}
