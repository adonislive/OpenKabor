/* 0x10011c80 t3dGetPointLightLightInstance: the light that a point light shows. t3dGetCompositeSpriteDefinitionNumShares has the same
   code; the linker kept one copy. */
#include "Lightapi.h"

T3D_LIGHTINSTANCE* __cdecl t3dGetPointLightLightInstance(T3D_POINTLIGHT* light)   /* 0x10011c80 */
{
    return light->light;
}
