/* 0x1001a100 t3dSetPointLightLightInstance: sets the light that a point light shows. Gives 0. */
#include "Lightapi.h"

int __cdecl t3dSetPointLightLightInstance(T3D_POINTLIGHT* point, T3D_LIGHTINSTANCE* light)   /* 0x1001a100 */
{
    point->light->shareCount--;
    point->light = light;
    light->shareCount++;
    return 0;
}
