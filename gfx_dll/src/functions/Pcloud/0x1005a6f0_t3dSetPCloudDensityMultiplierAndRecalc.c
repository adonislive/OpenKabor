// COMPILE_FLAGS: /O2
/* 0x1005a6f0 t3dSetPCloudDensityMultiplierAndRecalc: as t3dSetPCloudDensityMultiplier 0x1005a6d0, and the clouds the world has already may have
   that many particles too. If they now have too many, those live on until their time is over. How fast new ones come changes only with
   flag 0x40000. With the multiplier that is set already nothing happens. Gives 0.
   The DLL's own mistake: a cloud without flag 0x40000 that was made while the multiplier was 0 starts no particles of its own afterwards
   either (t3dInitPCloudInstBase 0x1005ca30). */
#include "Pcloud.h"

int __cdecl t3dSetPCloudDensityMultiplierAndRecalc(T3D_WORLD* world, float multiplier)
{
    unsigned int i;
    T3D_PARTICLECLOUDINSTANCE* cloud;
    float count;

    if (multiplier != g_fPCloudDensityMultiplier) {
        if (world != NULL) {
            for (i = 0; i < world->maxParticleCloudInstances; i++) {
                cloud = (T3D_PARTICLECLOUDINSTANCE*)world->particleCloudInstanceList[i];
                /* a free place holds the number of the next one, no pointer */
                if ((unsigned int)cloud > world->maxParticleCloudInstances && cloud->type == 0x4d) {
                    count = (float)cloud->definition->base.count * multiplier;
                    cloud->base.maxLiveCount = 0;
                    t3dUpdateParticleCloud(&cloud->base);
                    cloud->base.maxLiveCount = (int)count;
                    t3dUpdateParticleCloud(&cloud->base);
                }
            }
        }
        if (g_fPCloudDensityMultiplier != multiplier)
            g_fPCloudDensityMultiplier = multiplier;
    }
    return 0;
}
