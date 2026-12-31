/* 0x1001ab60 t3dGetDirectionalLightCurrentIntensity: the intensity of the frame that a directional light's light shows. */
#include "Lightapi.h"

float __cdecl t3dGetDirectionalLightCurrentIntensity(DirectionalLight* light)   /* 0x1001ab60 */
{
    return getLightIntensity(light->light);
}
