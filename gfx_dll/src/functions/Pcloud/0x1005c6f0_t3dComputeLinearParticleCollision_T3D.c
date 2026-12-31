// COMPILE_FLAGS: /O2
/* 0x1005c6f0 t3dComputeLinearParticleCollision_T3D: works out when and how a new particle ends. It looks along the straight way the particle goes
   in its whole life (gravity is left out) for the first thing in the world it hits: a face, water, lava or slime. The particle then dies just
   before that place, and hitFlags says what it was; without a hit it lives as long as the cloud says. Always gives 1.
   t3dComputeLinearParticleCollision 0x100f6a08 points here from the start. */
#include "Pcloud.h"

int __cdecl t3dComputeLinearParticleCollision_T3D(T3D_PARTICLECLOUDINSTANCE_BASE* cloud, T3D_PARTICLE* particle)
{
    unsigned int lifespan = cloud->lifespan;
    float lifetime = (float)lifespan;
    T3D_WORLD* world = cloud->worldInfo->world;
    struct _T3D_tagRENDERCONTEXT* context = cloud->worldInfo->context;
    T3D_XYZ end;
    S3D_RAYCOLLISION hit;
    float fraction;

    end.x = lifetime * particle->vel.x * 0.001f + particle->pos.x;
    end.y = lifetime * particle->vel.y * 0.001f + particle->pos.y;
    end.z = lifetime * particle->vel.z * 0.001f + particle->pos.z;
    if (s3dCollideRaySegmentWithWorld(world, context, &particle->pos, &end, 0xe0000000 /* water, lava, slime */, 0,
                                      t3dComputeLinearParticleCollisionActorFilter_T3D,
                                      t3dComputeLinearParticleCollisionRenderMethodFilter_T3D, 0, &hit)) {
        end.x -= particle->pos.x;
        end.y -= particle->pos.y;
        end.z -= particle->pos.z;
        fraction = hit.fraction - 0.001f;
        if (fraction < 0.0f)
            fraction = 0.0f;
        particle->hitPlace.x = fraction * end.x + particle->pos.x;
        particle->hitPlace.y = fraction * end.y + particle->pos.y;
        particle->hitPlace.z = fraction * end.z + particle->pos.z;
        if (hit.regionFlags != 0)
            particle->hitFlags = hit.regionFlags;
        else
            particle->hitFlags = 1;
        particle->deathTime = (int)(fraction * lifetime) + particle->birthTime;
    } else {
        particle->hitFlags = 0;
        particle->deathTime = particle->birthTime + lifespan;
    }
    return 1;
}
