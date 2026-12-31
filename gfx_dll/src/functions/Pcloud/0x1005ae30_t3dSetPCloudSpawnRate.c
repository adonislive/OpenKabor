// COMPILE_FLAGS: /O2
/* 0x1005ae30 t3dSetPCloudSpawnRate: sets how often a cloud makes a new particle: the milliseconds from one to the next, 0 for one at
   each update. With flag 0x40000 t3dPaintParticleCloud 0x1005b160 works it out from the definition again. Gives 0. */
#include "Pcloud.h"

int __cdecl t3dSetPCloudSpawnRate(T3D_PARTICLECLOUDINSTANCE* cloud, unsigned int rate)
{
    cloud->base.spawnRate = rate;
    return 0;
}
