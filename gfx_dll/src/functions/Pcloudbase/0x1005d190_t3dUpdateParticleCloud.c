// COMPILE_FLAGS: /O2
/* 0x1005d190 t3dUpdateParticleCloud: brings a cloud up to its currentTime. It moves the living particles on. A dead one that has hit
   something goes on in childCloud, or in childCloud2 when it came to water or there is no childCloud; without such a cloud, or
   when it only got too old, its place is free again. Then, until stopTime, it makes new ones: with flag 4 one for each that ended without going on,
   and one for each spawnRate milliseconds that have passed (0: one each time), up to maxLiveCount living ones in all. Where they
   start and which way they go: spawnType in Pcloudbase.h. Gives 0. Name as in the Mac symbols.
   The DLL's own mistake, here and in t3dRespawnDeadParticleInCloud: a random angle is 0 to 511 times 2 pi, but the sine table counts 512
   to the circle. The angle is random either way, so one doesn't see it. */
/* One sum of two registers in spawn case 1 depends on how many variables the whole function has: VC6 puts the greater of
   two hashes first, and the hash of a temporary comes from its number. With freeParticle written out four times instead
   of inline there are fewer variables, and that sum turns over. */
#include <stdlib.h>
#include "Pcloudbase.h"
#include "RenderFunctions.h"
#include "Mfloat.h"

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

/* the body of allocateAndInitializeParticle (0x1005e8b0), which the DLL has inline here */
static __inline void startParticle(T3D_PARTICLECLOUDINSTANCE_BASE* cloud, T3D_XYZ* pos, T3D_XYZ* vel, float age)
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

/* takes a particle out of the live list and puts it at the front of the free one; inline in all four places, and there is
   no copy of its own in the DLL and no name in the Mac symbols (the name is ours) */
static __inline void freeParticle(T3D_PARTICLECLOUDINSTANCE_BASE* cloud, int index)
{
    T3D_PARTICLE* particle;

    cloud->liveCount--;
    particle = &cloud->particles[index];
    if (particle->next != -1)
        cloud->particles[particle->next].prev = particle->prev;
    if (particle->prev != -1)
        cloud->particles[particle->prev].next = particle->next;
    else
        cloud->liveHead = particle->next;
    particle->next = cloud->freeHead;
    cloud->freeHead = index;
}

int __cdecl t3dUpdateParticleCloud(T3D_PARTICLECLOUDINSTANCE_BASE* cloud)
{
    unsigned int elapsed;
    int childReady;
    int child2Ready;
    int respawnCount;
    float dt;
    int index;
    int next;
    T3D_PARTICLE* p;
    float radius;
    float angle;
    float angle2;
    float cosine;
    float sine;
    float x;                /* a place across the normal; after that the age of the new particle, in seconds */
    float y;
    unsigned int spawnCount;
    int i;
    T3D_XYZ pos;
    T3D_XYZ dir;
    float matrix[9];
    float childMatrix[9];
    float child2Matrix[9];

    childReady = 0;
    child2Ready = 0;
    respawnCount = 0;
    if (cloud->lastUpdateTime == 0)
        cloud->lastUpdateTime = cloud->currentTime;
    elapsed = cloud->currentTime - cloud->lastUpdateTime;
    cloud->lastUpdateTime = cloud->currentTime;
    if (cloud->gravity.object != 0)
        t3dEvaluateInheritedXYZ(cloud, &cloud->gravity);
    index = cloud->liveHead;
    dt = (float)elapsed * fOneOneThousandth;
    while (index != -1) {
        p = &cloud->particles[index];
        next = p->next;
        if (cloud->currentTime < p->deathTime) {
            t3dUpdateParticle(cloud, p, dt, elapsed);
        } else if (p->hitFlags != 0) {
            if (cloud->childCloud != NULL && p->hitFlags != 0x80000000) {
                p->pos = p->hitPlace;
                if (!childReady) {
                    t3dUpdateSpawnMatrix(cloud->childCloud, childMatrix);
                    childReady = 1;
                }
                t3dRespawnDeadParticleInCloud(cloud->childCloud, p, childMatrix);
                freeParticle(cloud, index);
            } else if (cloud->childCloud2 != NULL) {
                p->pos = p->hitPlace;
                if (!child2Ready) {
                    t3dUpdateSpawnMatrix(cloud->childCloud2, child2Matrix);
                    child2Ready = 1;
                }
                t3dRespawnDeadParticleInCloud(cloud->childCloud2, p, child2Matrix);
                freeParticle(cloud, index);
            } else {
                freeParticle(cloud, index);
                if (cloud->flags & 4)
                    respawnCount++;
            }
        } else {
            freeParticle(cloud, index);
            if (cloud->flags & 4)
                respawnCount++;
        }
        index = next;
    }

    if (cloud->stopTime == 0 || cloud->currentTime < cloud->stopTime) {
        if (cloud->spawnRate != 0)
            spawnCount = (cloud->leftoverTime + elapsed) / cloud->spawnRate;
        else
            spawnCount = 1;
        respawnCount += spawnCount;
        cloud->leftoverTime += elapsed - cloud->spawnRate * spawnCount;
        if (cloud->liveCount + respawnCount > (unsigned int)cloud->maxLiveCount)
            respawnCount = cloud->maxLiveCount - cloud->liveCount;
        if (respawnCount > 0)
            t3dUpdateSpawnMatrix(cloud, matrix);
        switch (cloud->definition->spawnType) {
        case 0:
            for (i = 0; i < respawnCount; i++) {
                pos.x = (float)rand() * (cloud->spawnMax.x - cloud->spawnMin.x) / 32767.0f + cloud->spawn.xyz.x + cloud->spawnMin.x;
                pos.y = (float)rand() * (cloud->spawnMax.y - cloud->spawnMin.y) / 32767.0f + cloud->spawn.xyz.y + cloud->spawnMin.y;
                pos.z = (float)rand() * (cloud->spawnMax.z - cloud->spawnMin.z) / 32767.0f + cloud->spawn.xyz.z + cloud->spawnMin.z;
                x = dt * fLookupBy1024[rand() & 0x3ff];
                startParticle(cloud, &pos, &cloud->spawnNormal, x);
            }
            break;
        case 1:
            for (i = 0; i < respawnCount; i++) {
                radius = cloud->spawnRadius;
                angle = (float)(rand() & 0x1ff) * 6.2831855f;
                angle2 = (float)(rand() & 0x1ff) * 6.2831855f;
                dir.x = t3dFloatFastSine(angle2) * t3dFloatFastCosine(angle);
                dir.y = t3dFloatFastSine(angle2) * t3dFloatFastSine(angle);
                dir.z = t3dFloatFastCosine(angle2);
                pos.x = dir.x * radius + cloud->spawn.xyz.x;
                pos.y = dir.y * radius + cloud->spawn.xyz.y;
                pos.z = dir.z * radius + cloud->spawn.xyz.z;
                x = dt * fLookupBy1024[rand() & 0x3ff];
                startParticle(cloud, &pos, &dir, x);
            }
            break;
        case 2:
            for (i = 0; i < respawnCount; i++) {
                radius = cloud->spawnRadius;
                angle = (float)(rand() & 0x1ff) * 6.2831855f;
                cosine = t3dFloatFastCosine(angle);
                sine = t3dFloatFastSine(angle);
                x = cosine * radius;
                y = sine * radius;
                dir.x = cosine * matrix[0] + sine * matrix[3];
                dir.y = cosine * matrix[1] + sine * matrix[4];
                dir.z = cosine * matrix[2] + sine * matrix[5];
                pos.x = x * matrix[0] + y * matrix[3] + cloud->spawn.xyz.x;
                pos.y = x * matrix[1] + y * matrix[4] + cloud->spawn.xyz.y;
                pos.z = x * matrix[2] + y * matrix[5] + cloud->spawn.xyz.z;
                x = dt * fLookupBy1024[rand() & 0x3ff];
                startParticle(cloud, &pos, &dir, x);
            }
            break;
        case 3:
            for (i = 0; i < respawnCount; i++) {
                pos = cloud->spawn.xyz;
                /* here: how far it goes aside for 1 along the normal */
                radius = t3dFloatFastSine((float)rand() * cloud->spawnAngle / 32767.0f);
                angle = (float)(rand() & 0x1ff) * 6.2831855f;
                cosine = t3dFloatFastCosine(angle) * radius;
                sine = t3dFloatFastSine(angle) * radius;
                dir.x = cosine * matrix[0] + sine * matrix[3] + matrix[6];
                dir.y = cosine * matrix[1] + sine * matrix[4] + matrix[7];
                dir.z = cosine * matrix[2] + sine * matrix[5] + matrix[8];
                x = dt * fLookupBy1024[rand() & 0x3ff];
                startParticle(cloud, &pos, &dir, x);
            }
            break;
        case 4:
            for (i = 0; i < respawnCount; i++) {
                radius = (float)rand() * cloud->spawnRadius / 32767.0f;
                angle = (float)(rand() & 0x1ff) * 6.2831855f;
                x = t3dFloatFastCosine(angle) * radius;
                y = t3dFloatFastSine(angle) * radius;
                pos.x = x * matrix[0] + y * matrix[3] + cloud->spawn.xyz.x;
                pos.y = x * matrix[1] + y * matrix[4] + cloud->spawn.xyz.y;
                pos.z = x * matrix[2] + y * matrix[5] + cloud->spawn.xyz.z;
                x = dt * fLookupBy1024[rand() & 0x3ff];
                startParticle(cloud, &pos, &cloud->spawnNormal, x);
            }
            break;
        case 5:
            for (i = 0; i < respawnCount; i++) {
                radius = cloud->spawnRadius;
                angle = (float)(rand() & 0x1ff) * 6.2831855f;
                x = t3dFloatFastCosine(angle) * radius;
                y = t3dFloatFastSine(angle) * radius;
                pos.x = x * matrix[0] + y * matrix[3] + cloud->spawn.xyz.x;
                pos.y = x * matrix[1] + y * matrix[4] + cloud->spawn.xyz.y;
                pos.z = x * matrix[2] + y * matrix[5] + cloud->spawn.xyz.z;
                x = dt * fLookupBy1024[rand() & 0x3ff];
                startParticle(cloud, &pos, &cloud->spawnNormal, x);
            }
            break;
        }
    }
    return 0;
}
