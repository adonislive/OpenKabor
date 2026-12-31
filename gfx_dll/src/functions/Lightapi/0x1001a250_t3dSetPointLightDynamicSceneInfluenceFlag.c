/* 0x1001a250 t3dSetPointLightDynamicSceneInfluenceFlag: from now on a point light shines on what moves. Gives 0.
   t3dSetDirectionalLightDynamicSceneInfluenceFlag has the same code; the linker kept one copy. */
#include "Lightapi.h"

int __cdecl t3dSetPointLightDynamicSceneInfluenceFlag(T3D_POINTLIGHT* light)   /* 0x1001a250 */
{
    light->flags |= 0x10000000;
    return 0;
}
