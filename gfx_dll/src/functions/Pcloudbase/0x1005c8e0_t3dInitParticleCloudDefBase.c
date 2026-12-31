// COMPILE_FLAGS: /O2
/* 0x1005c8e0 t3dInitParticleCloudDefBase: fills the part that all particle cloud definitions have; what the values mean stands at
   PCloudDefBase in Pcloudbase.h. A place or direction that is not given (NULL) becomes 0, a color 255, 255, 255; spawnMin and spawnMax are
   left as they are then (0 in a new definition). Gives 0. */
#include "Pcloudbase.h"

int __cdecl t3dInitParticleCloudDefBase(PCloudDefBase* definition, int particleType, int flags, unsigned int count, float gravityStrength,
                                        T3D_XYZ* gravity, T3D_XYZ* min, T3D_XYZ* max, int spawnType, int duration,
                                        T3D_XYZ* spawnMin, T3D_XYZ* spawnMax, T3D_XYZ* spawnNormal, float spawnRadius, float spawnAngle,
                                        int lifespan, float velocityScale, unsigned int spawnRate, float spawnScale, T3D_RGB* color)
{
    definition->particleType = particleType;
    definition->flags = flags;
    definition->count = count;
    definition->gravityStrength = gravityStrength;
    if (gravity)
        definition->gravity = *gravity;
    else {
        definition->gravity.x = 0.0f;
        definition->gravity.y = 0.0f;
        definition->gravity.z = 0.0f;
    }
    if (min)
        definition->min = *min;
    else {
        definition->min.x = 0.0f;
        definition->min.y = 0.0f;
        definition->min.z = 0.0f;
    }
    if (max)
        definition->max = *max;
    else {
        definition->max.x = 0.0f;
        definition->max.y = 0.0f;
        definition->max.z = 0.0f;
    }
    definition->spawnType = spawnType;
    definition->duration = duration;
    if (spawnMin)
        definition->spawnMin = *spawnMin;
    if (spawnMax)
        definition->spawnMax = *spawnMax;
    if (spawnNormal)
        definition->spawnNormal = *spawnNormal;
    else {
        definition->spawnNormal.x = 0.0f;
        definition->spawnNormal.y = 0.0f;
        definition->spawnNormal.z = 0.0f;
    }
    definition->spawnRadius = spawnRadius;
    definition->spawnAngle = spawnAngle;
    definition->lifespan = lifespan;
    definition->velocityScale = velocityScale;
    definition->spawnRate = spawnRate;
    definition->spawnScale = spawnScale;
    if (color)
        definition->color = *color;
    else
        definition->color.b = definition->color.g = definition->color.r = 0xFF;
    return 0;
}
