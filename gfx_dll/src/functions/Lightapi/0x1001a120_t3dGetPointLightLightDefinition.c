/* 0x1001a120 t3dGetPointLightLightDefinition: the definition of the light that a point light shows. */
#include "Lightapi.h"

T3D_LIGHTDEFINITION* __cdecl t3dGetPointLightLightDefinition(T3D_POINTLIGHT* light)   /* 0x1001a120 */
{
    return light->light->definition;
}
