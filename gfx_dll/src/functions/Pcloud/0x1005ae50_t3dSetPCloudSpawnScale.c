// COMPILE_FLAGS: /O2
/* 0x1005ae50 t3dSetPCloudSpawnScale: sets how large a cloud's particles are drawn, also those it has already. Points and lines have no size.
   Gives 0. */
#include "Pcloud.h"

int __cdecl t3dSetPCloudSpawnScale(T3D_PARTICLECLOUDINSTANCE* cloud, float scale)
{
    cloud->base.spawnScale = scale;
    return 0;
}
