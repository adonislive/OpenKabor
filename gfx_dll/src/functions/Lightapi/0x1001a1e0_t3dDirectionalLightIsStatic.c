/* 0x1001a1e0 t3dDirectionalLightIsStatic: whether a directional light never moves. t3dPointLightIsStatic has the same code; the linker
   kept one copy. */
#include "Lightapi.h"

int __cdecl t3dDirectionalLightIsStatic(DirectionalLight* light)   /* 0x1001a1e0 */
{
    return (light->flags & 0x80000000) != 0;
}
