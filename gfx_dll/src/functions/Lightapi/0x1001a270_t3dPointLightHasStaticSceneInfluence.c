/* 0x1001a270 t3dPointLightHasStaticSceneInfluence: whether a point light shines on what stands still.
   t3dDirectionalLightHasStaticSceneInfluence has the same code; the linker kept one copy. */
#include "Lightapi.h"

int __cdecl t3dPointLightHasStaticSceneInfluence(T3D_POINTLIGHT* light)   /* 0x1001a270 */
{
    return (light->flags & 0x20000000) != 0;
}
