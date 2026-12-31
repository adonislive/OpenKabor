// COMPILE_FLAGS: /O2
/* 0x1005add0 t3dSetPCloudSpawnAngle: sets how wide the cone around the spawn normal is that a cloud's new particles go in (spawn type 3), as an
   angle of which 512 make the circle; above 128 it gets no wider. Gives 0. */
#include "Pcloud.h"

int __cdecl t3dSetPCloudSpawnAngle(T3D_PARTICLECLOUDINSTANCE* cloud, float angle)
{
    cloud->base.spawnAngle = angle;
    return 0;
}
