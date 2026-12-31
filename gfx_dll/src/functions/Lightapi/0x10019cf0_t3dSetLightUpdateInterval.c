/* 0x10019cf0 t3dSetLightUpdateInterval: sets how long a frame of a light lasts, in milliseconds. Gives 0. */
#include "Lightapi.h"

int __cdecl t3dSetLightUpdateInterval(T3D_LIGHTINSTANCE* light, int time)   /* 0x10019cf0 */
{
    light->updateInterval = time;
    return 0;
}
