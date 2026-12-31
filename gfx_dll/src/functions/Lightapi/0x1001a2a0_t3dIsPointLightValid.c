/* 0x1001a2a0 t3dIsPointLightValid: 0 when this is a point light, else -49858. */
#include "Lightapi.h"

int __cdecl t3dIsPointLightValid(T3D_POINTLIGHT* light)   /* 0x1001a2a0 */
{
    int result = 0;

    if (light->type != 0x1e)
        result = -49858;
    return result;
}
