// COMPILE_FLAGS: /O2
/* 0x1005ae10 t3dSetPCloudSpawnVelocity: sets how fast a cloud's new particles go, per second; except with spawn type 1 the length of the spawn normal
   counts in too. With flag 0x40000 t3dPaintParticleCloud 0x1005b160 works it out from the definition again. Gives 0. */
#include "Pcloud.h"

int __cdecl t3dSetPCloudSpawnVelocity(T3D_PARTICLECLOUDINSTANCE* cloud, float velocity)
{
    cloud->base.velocityScale = velocity;
    return 0;
}
