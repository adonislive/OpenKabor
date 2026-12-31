// COMPILE_FLAGS: /O2
/* 0x1005ae70 t3dSetPCloudColor: sets the color a cloud's particles are drawn in, also those it has already. Points and lines don't get it, they
   are drawn in the color of the rain. Gives 0. */
#include "Pcloud.h"

int __cdecl t3dSetPCloudColor(T3D_PARTICLECLOUDINSTANCE* cloud, T3D_RGB* color)
{
    cloud->base.color = *color;
    return 0;
}
