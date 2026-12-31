/* 0x1001a270 t3dDirectionalLightHasStaticSceneInfluence: whether a directional light shines on what stands still.
   t3dPointLightHasStaticSceneInfluence has the same code; the linker kept one copy. */
#include "Lightapi.h"

int __cdecl t3dDirectionalLightHasStaticSceneInfluence(DirectionalLight* light)   /* 0x1001a270 */
{
    return (light->flags & 0x20000000) != 0;
}
