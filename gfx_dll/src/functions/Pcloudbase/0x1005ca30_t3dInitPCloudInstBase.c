// COMPILE_FLAGS: /O2
/* 0x1005ca30 t3dInitPCloudInstBase: fills the part that all particle clouds have, from their definition, and allocates the particles. startTime:
   the world's time, from which the definition's duration counts, both in milliseconds; density: the share of the
   definition's particles the cloud may have, 1.0: all, 0: none; place: where in the world; childCloud, childCloud2: the clouds dead
   particles go on in, or NULL. Gives 0, or -1 when there are more particles than fit in 100 MB (t3dAllocateMemory).
   Two mistakes of the DLL's own: a density above 1.0 lets the cloud have more particles than are allocated, and the first one too many would be
   written in front of them (number -1); eqgame sets 1.0 at most. And at density 0 spawnRate becomes -1, one particle in 49 days. Setting a
   higher density later (t3dSetPCloudDensityMultiplierAndRecalc 0x1005a6f0) raises only maxLiveCount, so a cloud without flag 0x40000 that
   was made at density 0 still starts no particles of its own then. */
#include "Pcloudbase.h"
#include "T3dmem.h"

int __cdecl t3dInitPCloudInstBase(T3D_PARTICLECLOUDINSTANCE_BASE* cloud, PCloudDefBase* definition, int startTime, float density, T3D_XYZ* place,
                                  T3D_PARTICLECLOUDINSTANCE_BASE* childCloud, T3D_PARTICLECLOUDINSTANCE_BASE* childCloud2)
{
    unsigned int i;

    cloud->definition = definition;
    cloud->flags = definition->flags;
    cloud->liveCount = 0;
    cloud->maxLiveCount = (int)((float)definition->count * density);
    if (definition->count) {
        cloud->particles = (T3D_PARTICLE*)t3dAllocateMemory(definition->count * sizeof(T3D_PARTICLE));
        if (!cloud->particles)
            return -1;
        for (i = 0; i < definition->count; i++)
            cloud->particles[i].next = i + 1;
        cloud->particles[i - 1].next = -1;
    } else
        cloud->particles = 0;
    cloud->freeHead = 0;
    cloud->liveHead = -1;
    cloud->gravityStrength = definition->gravityStrength;
    if (cloud->gravityStrength != 0.0f)
        cloud->flags |= 0x1000;
    cloud->gravity.object = 0;
    cloud->gravity.xyz = definition->gravity;
    cloud->min = definition->min;
    cloud->min.x += place->x;
    cloud->min.y += place->y;
    cloud->min.z += place->z;
    cloud->max = definition->max;
    cloud->max.x += place->x;
    cloud->max.y += place->y;
    cloud->max.z += place->z;
    cloud->spawn.object = 0;
    cloud->spawn.xyz = *place;
    cloud->spawnMin = definition->spawnMin;
    cloud->spawnMax = definition->spawnMax;
    t3dSetPCloudBaseSpawnNormal(cloud, &definition->spawnNormal);
    cloud->spawnRadius = definition->spawnRadius;
    cloud->spawnAngle = definition->spawnAngle;
    cloud->lifespan = definition->lifespan;
    cloud->velocityScale = definition->velocityScale;
    if (density > 0.0f)
        cloud->spawnRate = (int)((float)definition->spawnRate * (1.0f / density));
    else
        cloud->spawnRate = -1;
    cloud->spawnScale = definition->spawnScale;
    cloud->stopTime = definition->duration ? definition->duration + startTime : 0;
    cloud->color = definition->color;
    cloud->lastUpdateTime = 0;
    cloud->leftoverTime = 0;
    cloud->worldInfo = 0;
    cloud->childCloud = childCloud;
    cloud->childCloud2 = childCloud2;
    cloud->frameCount = 1;
    cloud->frameStep = 0;
    cloud->firstFrame = 0;
    return 0;
}
