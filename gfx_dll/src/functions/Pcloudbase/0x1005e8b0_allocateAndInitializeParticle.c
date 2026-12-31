// COMPILE_FLAGS: /O2
/* 0x1005e8b0 allocateAndInitializeParticle (our name): starts a new particle at pos, as one that is `age` seconds old already. vel is its
   direction; the speed comes from the cloud's velocityScale. With flags 8, 0x10 and 0x20 its x, y and z are counted from the camera. It
   lives for the cloud's lifespan, or with flag 2 as t3dComputeLinearParticleCollision finds. The caller has to see that one is free. */
#include <stdlib.h>
#include "Pcloudbase.h"
#include "RenderFunctions.h"

/* the body of allocateParticleFromPool (0x1005ea30), which the DLL has inline here */
static __inline int allocateParticle(T3D_PARTICLECLOUDINSTANCE_BASE* cloud)
{
    int index;
    int head;

    index = cloud->freeHead;
    head = cloud->liveHead;
    if (index != -1) {
        cloud->liveCount++;
        cloud->freeHead = cloud->particles[index].next;
        cloud->particles[index].next = head;
        cloud->particles[index].prev = -1;
        if (head != -1)
            cloud->particles[head].prev = index;
        cloud->liveHead = index;
    }
    return index;
}

void __cdecl allocateAndInitializeParticle(T3D_PARTICLECLOUDINSTANCE_BASE* cloud, T3D_XYZ* pos, T3D_XYZ* vel, float age)
{
    T3D_PARTICLE* particle;
    int ms;

    particle = &cloud->particles[allocateParticle(cloud)];
    particle->pos = *pos;
    if (cloud->flags & 8)
        particle->pos.x -= cloud->minusCameraPos.x;
    if (cloud->flags & 0x10)
        particle->pos.y -= cloud->minusCameraPos.y;
    if (cloud->flags & 0x20)
        particle->pos.z -= cloud->minusCameraPos.z;
    particle->vel = *vel;
    particle->vel.x *= cloud->velocityScale;
    particle->vel.y *= cloud->velocityScale;
    particle->vel.z *= cloud->velocityScale;
    convertFloatToInt(age * 1000.0f, &ms);
    particle->birthTime = cloud->currentTime - ms;
    if (cloud->flags & 2)
        t3dComputeLinearParticleCollision(cloud, particle);
    else
        particle->deathTime = cloud->lifespan + particle->birthTime;
    particle->brownian = rand() & 0x1f;
    if (cloud->frameCount != 1) {
        particle->frame = cloud->firstFrame;
        particle->nextFrameTime = cloud->frameStep + particle->birthTime;
    }
    t3dUpdateParticle(cloud, particle, age, ms);
}
