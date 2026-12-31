/* 0x10011e50 t3dGetPointLightRadiusOfInfluence: how far a point light reaches. t3dGetCompositeSpriteDefinitionBoundingRadius has the
   same code; the linker kept one copy. */
#include "Lightapi.h"

float __cdecl t3dGetPointLightRadiusOfInfluence(T3D_POINTLIGHT* light)   /* 0x10011e50 */
{
    return light->radiusOfInfluence;
}
