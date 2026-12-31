// COMPILE_FLAGS: /O2
/* 0x1005ce60 t3dUpdateParticle: moves a particle on by dt seconds, by its velocity and by the cloud's gravity, which is a direction, or a
   point it is drawn to (flag 0x800). With flag 0x40 a particle more than 200 from the camera along an axis comes in again on the other
   side; with flag 0x400 the cloud's bounds grow with it. Its frame counter goes on to the cloud's currentTime + time (thousandths of a
   second). Gives 0. Name as in the Mac symbols.
   The DLL's own mistakes: half a step of gravity is taken from the place instead of added to it, so a particle falls a little too slowly,
   the more so the more time there is between two updates. And the loop over the frames would never end for a cloud whose blit sprite has
   several frames but 0 as the time for one. */
/* The chained copy of the bounds (max = min = pos) matters: written as two copies, the function has one expression more or
   less before the loop, and VC6 then adds time + currentTime the other way round there. */
#include "Pcloudbase.h"

int __cdecl t3dUpdateParticle(T3D_PARTICLECLOUDINSTANCE_BASE* cloud, T3D_PARTICLE* particle, float dt, unsigned long time)
{
    T3D_XYZ d;

    particle->pos.x += particle->vel.x * dt;
    particle->pos.y += particle->vel.y * dt;
    particle->pos.z += particle->vel.z * dt;
    if (cloud->flags & 0x1000) {
        if (cloud->flags & 0x800) {
            d.x = cloud->gravity.xyz.x - particle->pos.x;
            d.y = cloud->gravity.xyz.y - particle->pos.y;
            d.z = cloud->gravity.xyz.z - particle->pos.z;
            particle->pos.x -= d.x * cloud->gravityStrength * dt * dt * 0.5f;
            particle->pos.y -= d.y * cloud->gravityStrength * dt * dt * 0.5f;
            particle->pos.z -= d.z * cloud->gravityStrength * dt * dt * 0.5f;
            particle->vel.x += d.x * cloud->gravityStrength * dt;
            particle->vel.y += d.y * cloud->gravityStrength * dt;
            particle->vel.z += d.z * cloud->gravityStrength * dt;
        } else {
            particle->pos.x -= cloud->gravity.xyz.x * cloud->gravityStrength * dt * dt * 0.5f;
            particle->pos.y -= cloud->gravity.xyz.y * cloud->gravityStrength * dt * dt * 0.5f;
            particle->pos.z -= cloud->gravity.xyz.z * cloud->gravityStrength * dt * dt * 0.5f;
            particle->vel.x += cloud->gravity.xyz.x * cloud->gravityStrength * dt;
            particle->vel.y += cloud->gravity.xyz.y * cloud->gravityStrength * dt;
            particle->vel.z += cloud->gravity.xyz.z * cloud->gravityStrength * dt;
        }
    }
    if (cloud->flags & 0x40) {
        if (cloud->minusCameraPos.x + particle->pos.x < -200.0f)
            particle->pos.x += 400.0f;
        else if (cloud->minusCameraPos.x + particle->pos.x > 200.0f)
            particle->pos.x -= 400.0f;
        if (cloud->minusCameraPos.y + particle->pos.y < -200.0f)
            particle->pos.y += 400.0f;
        else if (cloud->minusCameraPos.y + particle->pos.y > 200.0f)
            particle->pos.y -= 400.0f;
        if (cloud->minusCameraPos.z + particle->pos.z < -200.0f)
            particle->pos.z += 400.0f;
        else if (cloud->minusCameraPos.z + particle->pos.z > 200.0f)
            particle->pos.z -= 400.0f;
    }
    if (cloud->flags & 0x400) {
        if (cloud->liveCount > 1) {
            if (particle->pos.x < cloud->min.x)
                cloud->min.x = particle->pos.x;
            if (particle->pos.y < cloud->min.y)
                cloud->min.y = particle->pos.y;
            if (particle->pos.z < cloud->min.z)
                cloud->min.z = particle->pos.z;
            if (particle->pos.x > cloud->max.x)
                cloud->max.x = particle->pos.x;
            if (particle->pos.y > cloud->max.y)
                cloud->max.y = particle->pos.y;
            if (particle->pos.z > cloud->max.z)
                cloud->max.z = particle->pos.z;
        } else {
            cloud->max = cloud->min = particle->pos;
        }
    }
    if (cloud->frameCount != 1) {
        while (particle->nextFrameTime < cloud->currentTime + time) {
            particle->frame++;
            if (particle->frame >= cloud->frameCount)
                particle->frame = 0;
            particle->nextFrameTime += cloud->frameStep;
        }
    }
    return 0;
}
