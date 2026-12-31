/* 0x1001a250 t3dSetDirectionalLightDynamicSceneInfluenceFlag: from now on a directional light shines on what moves. Gives 0.
   t3dSetPointLightDynamicSceneInfluenceFlag has the same code; the linker kept one copy. */
#include "Lightapi.h"

int __cdecl t3dSetDirectionalLightDynamicSceneInfluenceFlag(DirectionalLight* light)   /* 0x1001a250 */
{
    light->flags |= 0x10000000;
    return 0;
}
