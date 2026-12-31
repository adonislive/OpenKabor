/* 0x1001a760 t3dUnbindPointLight: a point light no longer goes with anything; it stays where it is. Gives 0. */
#include "Lightapi.h"

int __cdecl t3dUnbindPointLight(T3D_WORLD* world, T3D_POINTLIGHT* light)   /* 0x1001a760 */
{
    unbindPointLight(light);
    return 0;
}
