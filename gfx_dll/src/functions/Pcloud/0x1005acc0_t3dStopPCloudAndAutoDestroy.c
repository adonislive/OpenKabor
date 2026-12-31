// COMPILE_FLAGS: /O2
/* 0x1005acc0 t3dStopPCloudAndAutoDestroy: the cloud makes no new particles from now on, and gets flag 1: t3dPaintParticleCloud 0x1005b160
   destroys it once its last particle is gone. Gives 0. */
#include "Pcloud.h"

int __cdecl t3dStopPCloudAndAutoDestroy(T3D_WORLD* world, T3D_PARTICLECLOUDINSTANCE* cloud)
{
    cloud->base.flags |= 1;
    cloud->base.stopTime = world->time;
    return 0;
}
