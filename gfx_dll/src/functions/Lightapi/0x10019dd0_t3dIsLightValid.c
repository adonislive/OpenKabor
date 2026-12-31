/* 0x10019dd0 t3dIsLightValid: 0 when this is a light, else -49858. */
#include "Lightapi.h"

int __cdecl t3dIsLightValid(T3D_LIGHTINSTANCE* light)   /* 0x10019dd0 */
{
    int result = 0;

    if (light->type != 0x1d)
        result = -49858;
    return result;
}
