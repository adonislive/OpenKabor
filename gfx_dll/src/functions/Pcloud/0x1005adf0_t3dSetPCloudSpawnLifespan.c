// COMPILE_FLAGS: /O2
/* 0x1005adf0 t3dSetPCloudSpawnLifespan: sets how long a cloud's new particles live, in milliseconds. With flag 0x40000
   t3dPaintParticleCloud 0x1005b160 works it out from the definition again. Gives 0. */
#include "Pcloud.h"

int __cdecl t3dSetPCloudSpawnLifespan(T3D_PARTICLECLOUDINSTANCE* cloud, int lifespan)
{
    cloud->base.lifespan = lifespan;
    return 0;
}
