/* 0x1001a0d0 t3dGetPointLightCurrentIntensity: the intensity of the frame that a point light's light shows. */
#include "Lightapi.h"

float __cdecl t3dGetPointLightCurrentIntensity(T3D_POINTLIGHT* light)   /* 0x1001a0d0 */
{
    return getLightIntensity(light->light);
}
