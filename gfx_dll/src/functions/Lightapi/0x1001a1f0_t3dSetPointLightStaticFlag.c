/* 0x1001a1f0 t3dSetPointLightStaticFlag: from now on a point light never moves. Gives 0. t3dSetDirectionalLightStaticFlag has the same
   code; the linker kept one copy. */
#include "Lightapi.h"

int __cdecl t3dSetPointLightStaticFlag(T3D_POINTLIGHT* light)   /* 0x1001a1f0 */
{
    light->flags |= 0x80000000;
    return 0;
}
