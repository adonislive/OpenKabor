// COMPILE_FLAGS: /O2
/* 0x1005aca0 t3dSetPCloudDuration: the cloud makes no new particles after `duration` more milliseconds; 0 stops it at once (in a
   definition 0 means without end). Gives 0. */
#include "Pcloud.h"

int __cdecl t3dSetPCloudDuration(T3D_WORLD* world, T3D_PARTICLECLOUDINSTANCE* cloud, unsigned int duration)
{
    cloud->base.stopTime = world->time + duration;
    return 0;
}
