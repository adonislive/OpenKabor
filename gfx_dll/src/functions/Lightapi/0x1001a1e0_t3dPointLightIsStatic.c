/* 0x1001a1e0 t3dPointLightIsStatic: whether a point light never moves. t3dDirectionalLightIsStatic has the same code; the linker kept
   one copy. */
#include "Lightapi.h"

int __cdecl t3dPointLightIsStatic(T3D_POINTLIGHT* light)   /* 0x1001a1e0 */
{
    return (light->flags & 0x80000000) != 0;
}
