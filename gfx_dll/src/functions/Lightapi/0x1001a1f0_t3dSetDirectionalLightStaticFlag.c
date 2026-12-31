/* 0x1001a1f0 t3dSetDirectionalLightStaticFlag: from now on a directional light never moves. Gives 0. t3dSetPointLightStaticFlag has the
   same code; the linker kept one copy. */
#include "Lightapi.h"

int __cdecl t3dSetDirectionalLightStaticFlag(DirectionalLight* light)   /* 0x1001a1f0 */
{
    light->flags |= 0x80000000;
    return 0;
}
