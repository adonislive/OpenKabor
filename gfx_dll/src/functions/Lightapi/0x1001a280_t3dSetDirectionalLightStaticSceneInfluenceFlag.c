/* 0x1001a280 t3dSetDirectionalLightStaticSceneInfluenceFlag: from now on a directional light shines on what stands still. Gives 0.
   t3dSetPointLightStaticSceneInfluenceFlag has the same code; the linker kept one copy. */
#include "Lightapi.h"

int __cdecl t3dSetDirectionalLightStaticSceneInfluenceFlag(DirectionalLight* light)   /* 0x1001a280 */
{
    light->flags |= 0x20000000;
    return 0;
}
