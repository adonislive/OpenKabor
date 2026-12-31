/* 0x1001a280 t3dSetPointLightStaticSceneInfluenceFlag: from now on a point light shines on what stands still. Gives 0.
   t3dSetDirectionalLightStaticSceneInfluenceFlag has the same code; the linker kept one copy. */
#include "Lightapi.h"

int __cdecl t3dSetPointLightStaticSceneInfluenceFlag(T3D_POINTLIGHT* light)   /* 0x1001a280 */
{
    light->flags |= 0x20000000;
    return 0;
}
