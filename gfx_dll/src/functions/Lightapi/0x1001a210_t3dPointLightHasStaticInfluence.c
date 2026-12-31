/* 0x1001a210 t3dPointLightHasStaticInfluence: whether the regions a point light shines in are fixed. t3dIsActorInvisible has the same
   code; the linker kept one copy. */
#include "Lightapi.h"

int __cdecl t3dPointLightHasStaticInfluence(T3D_POINTLIGHT* light)   /* 0x1001a210 */
{
    return (light->flags & 0x40000000) != 0;
}
