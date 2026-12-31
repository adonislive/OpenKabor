/* 0x1001a130 t3dGetPointLightXYZ: copies a point light's place to position. Gives 0. s3dGetDMSpriteCenterOffset has the same code; the
   linker kept one copy. */
#include "Lightapi.h"

int __cdecl t3dGetPointLightXYZ(T3D_POINTLIGHT* light, T3D_XYZ* position)   /* 0x1001a130 */
{
    *position = light->position;
    return 0;
}
