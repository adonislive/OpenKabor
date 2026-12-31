/* 0x1001abb0 t3dGetDirectionalLightLightDefinition: the definition of the light that a directional light shows. */
#include "Lightapi.h"

T3D_LIGHTDEFINITION* __cdecl t3dGetDirectionalLightLightDefinition(DirectionalLight* light)   /* 0x1001abb0 */
{
    return light->light->definition;
}
