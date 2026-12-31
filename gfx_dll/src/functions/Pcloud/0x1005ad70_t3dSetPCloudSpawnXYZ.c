// COMPILE_FLAGS: /O2
/* 0x1005ad70 t3dSetPCloudSpawnXYZ: sets the place where a cloud makes its particles. When it follows an object
   (t3dBindParticleCloudSpawn 0x1005aa40), the object's place comes over it at the next new particle. Gives 0. */
#include "Pcloud.h"

int __cdecl t3dSetPCloudSpawnXYZ(T3D_PARTICLECLOUDINSTANCE* cloud, T3D_XYZ* place)
{
    cloud->base.spawn.xyz = *place;
    return 0;
}
