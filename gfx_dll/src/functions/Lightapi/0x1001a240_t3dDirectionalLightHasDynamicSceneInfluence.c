/* 0x1001a240 t3dDirectionalLightHasDynamicSceneInfluence: whether a directional light shines on what moves.
   t3dPointLightHasDynamicSceneInfluence has the same code; the linker kept one copy. */
#include "Lightapi.h"

int __cdecl t3dDirectionalLightHasDynamicSceneInfluence(DirectionalLight* light)   /* 0x1001a240 */
{
    return (light->flags & 0x10000000) != 0;
}
