/* 0x1001a240 t3dPointLightHasDynamicSceneInfluence: whether a point light shines on what moves.
   t3dDirectionalLightHasDynamicSceneInfluence has the same code; the linker kept one copy. */
#include "Lightapi.h"

int __cdecl t3dPointLightHasDynamicSceneInfluence(T3D_POINTLIGHT* light)   /* 0x1001a240 */
{
    return (light->flags & 0x10000000) != 0;
}
