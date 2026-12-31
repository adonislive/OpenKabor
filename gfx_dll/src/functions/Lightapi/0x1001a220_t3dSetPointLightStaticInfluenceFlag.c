/* 0x1001a220 t3dSetPointLightStaticInfluenceFlag: from now on the regions a point light shines in change only by
   t3dAddPointLightToRegion, t3dRemovePointLightFromRegion, t3dAddPointLightToZone and t3dRemovePointLightFromZone. Gives 0. */
#include "Lightapi.h"

int __cdecl t3dSetPointLightStaticInfluenceFlag(T3D_POINTLIGHT* light)   /* 0x1001a220 */
{
    light->flags |= 0x40000000;
    return 0;
}
