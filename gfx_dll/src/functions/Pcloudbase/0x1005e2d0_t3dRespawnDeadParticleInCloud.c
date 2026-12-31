// COMPILE_FLAGS: /O2
/* 0x1005e2d0 t3dRespawnDeadParticleInCloud: lets a particle that has died in another cloud go on in this one: a new particle starts at its
   place, as old as the time since then, in a direction by this cloud's spawn type. Nothing happens when the cloud has all the
   particles it may have. matrix: the axes from t3dUpdateSpawnMatrix, used by spawn types 2 and 3. Name and arguments as in the Mac symbols. */
#include <stdlib.h>
#include "Pcloudbase.h"
#include "RenderFunctions.h"
#include "Mfloat.h"

/* the body of allocateParticleFromPool (0x1005ea30), which the DLL has inline in case 0 (cases 1 and 2 call it) */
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

/* the body of allocateAndInitializeParticle (0x1005e8b0) after it takes a particle from the pool (index), which the DLL has
   inline in cases 0 to 2 (cases 3 to 5 call it). One copy for all six cases with the allocator inside, as the original
   probably was, lets VC6's inline budget run out in a different place: the allocator is then inlined in no case. */
static __inline void startParticle(T3D_PARTICLECLOUDINSTANCE_BASE* cloud, int index, T3D_XYZ* pos, T3D_XYZ* vel, float age)
{
    T3D_PARTICLE* particle;
    int ms;

    particle = &cloud->particles[index];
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

void __cdecl t3dRespawnDeadParticleInCloud(T3D_PARTICLECLOUDINSTANCE_BASE* cloud, T3D_PARTICLE* particle, float* matrix)
{
    float age;
    T3D_XYZ vel;

    if (cloud->liveCount >= cloud->maxLiveCount)
        return;
    age = (float)(cloud->currentTime - particle->deathTime) * fOneOneThousandth;
    switch (cloud->definition->spawnType) {
    case 0:
        startParticle(cloud, allocateParticle(cloud), &particle->pos, &cloud->spawnNormal, age);
        break;
    case 1: {
        float angle, angle2;

        angle = (float)(rand() & 0x1ff) * 6.2831855f;
        angle2 = (float)(rand() & 0x1ff) * 6.2831855f;
        vel.x = t3dFloatFastSine(angle2) * t3dFloatFastCosine(angle);
        vel.y = t3dFloatFastSine(angle2) * t3dFloatFastSine(angle);
        vel.z = t3dFloatFastCosine(angle2);
        startParticle(cloud, allocateParticleFromPool(cloud), &particle->pos, &vel, age);
        break;
    }
    case 2: {
        float angle, cosine, sine;

        angle = (float)(rand() & 0x1ff) * 6.2831855f;
        cosine = t3dFloatFastCosine(angle);
        sine = t3dFloatFastSine(angle);
        vel.x = cosine * matrix[0] + sine * matrix[3];
        vel.y = cosine * matrix[1] + sine * matrix[4];
        vel.z = cosine * matrix[2] + sine * matrix[5];
        startParticle(cloud, allocateParticleFromPool(cloud), &particle->pos, &vel, age);
        break;
    }
    case 3: {
        float aside, angle, cosine, sine;

        aside = t3dFloatFastSine((float)rand() * cloud->spawnAngle / 32767.0f);
        angle = (float)(rand() & 0x1ff) * 6.2831855f;
        cosine = t3dFloatFastCosine(angle) * aside;
        sine = t3dFloatFastSine(angle) * aside;
        vel.x = cosine * matrix[0] + sine * matrix[3] + matrix[6];
        vel.y = cosine * matrix[1] + sine * matrix[4] + matrix[7];
        vel.z = cosine * matrix[2] + sine * matrix[5] + matrix[8];
        allocateAndInitializeParticle(cloud, &particle->pos, &vel, age);
        break;
    }
    case 4:
        allocateAndInitializeParticle(cloud, &particle->pos, &cloud->spawnNormal, age);
        break;
    case 5:
        allocateAndInitializeParticle(cloud, &particle->pos, &cloud->spawnNormal, age);
        break;
    }
}
