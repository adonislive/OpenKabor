/* 0x1001ab90 t3dSetDirectionalLightLightInstance: sets the light that a directional light shows. Gives 0. */
#include "Lightapi.h"

int __cdecl t3dSetDirectionalLightLightInstance(DirectionalLight* directional, T3D_LIGHTINSTANCE* light)   /* 0x1001ab90 */
{
    directional->light->shareCount--;
    directional->light = light;
    light->shareCount++;
    return 0;
}
