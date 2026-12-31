// COMPILE_FLAGS: /O2
/* 0x1005adb0 t3dSetPCloudSpawnRadius: sets the radius of the sphere, circle or disc that a cloud's new particles start on (spawn types 1, 2, 4
   and 5). Gives 0. */
#include "Pcloud.h"

int __cdecl t3dSetPCloudSpawnRadius(T3D_PARTICLECLOUDINSTANCE* cloud, float radius)
{
    cloud->base.spawnRadius = radius;
    return 0;
}
