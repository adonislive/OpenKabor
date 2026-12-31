/* 0x10055ef0 CParticleSystem::ProcessFrame: moves the particles of every emitter on by the time since the last frame, lets the emitters make
   new ones and drops the emitters that are done, and writes each particle in view into the vertex buffer as two triangles, drawing them
   (Render) whenever the buffer is nearly full; what is in the buffer at the end is for the caller to draw. A frame counts for 1 second at
   most. Gives 0, -1 when the buffer can't be locked or unlocked or Render fails.
   A particle is drawn size wide and high; one along its axis (alongAxis) size wide and twice that long, and only its width grows and shrinks.
   One less than 1.5 pixels wide or long is left out.
   The DLL's own mistake: whether such a one is above or below the picture is asked with its width, not its length, so a long upright one
   vanishes at the upper and lower edge while part of it is still in the picture. */
// COMPILE_FLAGS: /O2
/* The order in which the compiler loads the two sides of a sum goes by its running numbers for variables and expressions, so these
   forms matter although they mean the same: the brackets round products inside sums, round the time step, the tangent, its argument
   and running; one c and s for the whole function; a T3D_XYZ for each of the points and distances; result set at the top, goto done on a
   failure, and 0 only at the end. */
#include <windows.h>
#include <mmsystem.h>
#include <stdlib.h>
#include <math.h>
#include "ParticleSystem.h"
#include "T3ddev.h"
#include "Zoneapi.h"
extern "C" {
#include "Hsprite.h"
#include "Quatern.h"
#include "Geom.h"
int t3dCalculateAccurateCoefficientsFromHeadingPitchRoll(float heading, float pitch, float roll, float m[3][3]);    /* 0x1007c7d0 */
int t3dHierarchicalSpriteUpdateAllTransformations(T3D_HIERARCHICALSPRITEINSTANCE* sprite, T3D_WORLD* world,
                                                  T3D_ACTORINSTANCE* actor);                                           /* 0x10044790 */
}

__inline void notFirst(void) { }
extern void notFirst(void);

extern const float longestFrameTime;        /* 0x100c756c, 1.0f: the longest time a frame counts for */

int CParticleSystem::ProcessFrame(T3D_WORLD* world, T3D_CAMERA* camera)
{
    T3D_CAMERA* cam = camera;
    int perRing = 1;                    /* for shapes 1 and 2: how many particles on a circle */
    int rings = 1;                      /* and how many circles */
    D3DTLVERTEX2* vertices;
    unsigned int vertexCount;
    unsigned int triCount;              /* of the current definition */
    unsigned int elapsed;
    int i;
    int j;
    float left, top, right, bottom, centerX, centerY;
    float focal, zScale, nearPlane, farPlane;
    T3D_XYZ eye;                        /* where the camera is */
    float toView[3][3];                 /* the turn from the world to the camera's view */
    float dt;                           /* the time this frame counts for, in seconds */
    float c, s;
    int result = -1;

    g_nParticlesRendered = 0;
    left = cam->renderWindowLeft;
    top = cam->renderWindowTop;
    centerX = cam->scaleX + cam->renderWindowLeft;
    right = cam->scaleX * 2.0f + cam->renderWindowLeft;
    centerY = cam->scaleY + cam->renderWindowTop;
    bottom = cam->scaleY * 2.0f + cam->renderWindowTop;
    zScale = cam->scaleZ;
    nearPlane = cam->hither;
    farPlane = cam->yon;
    eye = cam->position;
    toView[0][0] = cam->worldToEye[0][0];
    toView[0][1] = cam->worldToEye[1][0];
    toView[0][2] = cam->worldToEye[2][0];
    toView[1][0] = cam->worldToEye[0][1];
    toView[1][1] = cam->worldToEye[1][1];
    toView[1][2] = cam->worldToEye[2][1];
    toView[2][0] = cam->worldToEye[0][2];
    toView[2][1] = cam->worldToEye[1][2];
    focal = cam->scaleX / ((float)tan((cam->halfViewAngle * 0.012271847f)));    /* 2 pi / 512 */
    toView[2][2] = cam->worldToEye[2][2];

    elapsed = timeGetTime() - lastFrameTime;
    lastFrameTime += elapsed;
    dt = (elapsed * 0.001f);
    if (dt > longestFrameTime)   /* 0x100c756c */
        dt = longestFrameTime;   /* 0x100c756c */

    for (i = 0; i < emitterDefCount; i++) {
        emitterDefs[i]->firstVertex = 0;
        emitterDefs[i]->triangleCount = 0;
    }
    if (vertexBuffer->Lock(0, 0, (BYTE**)&vertices, D3DLOCK_DISCARD) < 0) {
        stfdebug("IDirect3DVertexBuffer8::Lock() failed to lock vertex buffer for particle system.\n");
        goto done;
    }
    vertexCount = 0;
    for (i = 0; i < emitterDefCount; i++) {
        CEmitterDef* def = emitterDefs[i];
        SEmitterDefData* data = def->data;
        float invGrowTime, invShrinkTime, invFadeInTime, invFadeOutTime;
        int constColor;                 /* 1: the color is the same all of a particle's life */
        CEmitter* emitter;
        CEmitter* prev;
        CEmitter* next;

        if (!def->usable)
            continue;
        invGrowTime = 0.0f;
        invShrinkTime = 0.0f;
        invFadeInTime = 0.0f;
        invFadeOutTime = 0.0f;
        if (data->growTime > 0.0f)
            invGrowTime = 1.0f / data->growTime;
        if (data->shrinkTime > 0.0f)
            invShrinkTime = 1.0f / data->shrinkTime;
        if (data->fadeInTime > 0.0f)
            invFadeInTime = 1.0f / data->fadeInTime;
        if (data->fadeOutTime > 0.0f)
            invFadeOutTime = 1.0f / data->fadeOutTime;
        constColor = data->startRed == data->endRed && data->startGreen == data->endGreen && data->startBlue == data->endBlue;

        emitter = def->emitters;
        def->firstVertex = vertexCount;
        triCount = 0;
        prev = NULL;
        for (; emitter != NULL; emitter = next) {
            EmitterParticle* p;
            EmitterParticle* last;

            next = emitter->next;
            if (emitter->timeLeft <= 0.0f) {
                if (emitter->oldestParticle == emitter->nextParticle) {
                    if (prev != NULL)
                        prev->next = next;
                    else
                        def->emitters = next;
                    delete emitter;
                    continue;
                }
                emitter->timeLeft = 0.0f;
            }
            if (emitter->actor != NULL && emitter->actor->lastRenderNumber != _t3dgGlobals.device.renderNumber) {
                T3D_HIERARCHICALSPRITEINSTANCE* sprite;
                if (emitter->actor->sprites != NULL
                    && (sprite = (T3D_HIERARCHICALSPRITEINSTANCE*)*emitter->actor->sprites) != NULL && sprite->type == 0x14)
                    t3dHierarchicalSpriteUpdateAllTransformations(sprite, world, emitter->actor);
                else
                    t3dCalculateAccurateCoefficientsFromHeadingPitchRoll(emitter->actor->location.heading, emitter->actor->location.pitch,
                                                                        emitter->actor->location.roll, emitter->actor->axes);
            }
            if (emitter->dag != NULL) {
                emitter->position.x = emitter->dag->position.x;
                emitter->position.y = emitter->dag->position.y;
                emitter->position.z = emitter->dag->position.z;
            } else if (emitter->actor != NULL) {
                emitter->position.x = emitter->actor->location.position.x;
                emitter->position.y = emitter->actor->location.position.y;
                emitter->position.z = emitter->actor->location.position.z;
            }
            if (data->useDagAxes == 1 && emitter->dag != NULL) {
                emitter->axisZ.x = -emitter->dag->axes[2][0];
                emitter->axisZ.y = -emitter->dag->axes[2][1];
                emitter->axisZ.z = -emitter->dag->axes[2][2];
                emitter->axisX.x = -emitter->dag->axes[0][0];
                emitter->axisX.y = -emitter->dag->axes[0][1];
                emitter->axisX.z = -emitter->dag->axes[0][2];
                emitter->axisY.x = -emitter->dag->axes[1][0];
                emitter->axisY.y = -emitter->dag->axes[1][1];
                emitter->axisY.z = -emitter->dag->axes[1][2];
            } else if (emitter->actor != NULL) {
                emitter->axisZ.x = emitter->actor->axes[2][0];
                emitter->axisZ.y = emitter->actor->axes[2][1];
                emitter->axisZ.z = emitter->actor->axes[2][2];
                emitter->axisX.x = emitter->actor->axes[0][0];
                emitter->axisX.y = emitter->actor->axes[0][1];
                emitter->axisX.z = emitter->actor->axes[0][2];
                emitter->axisY.x = -emitter->actor->axes[1][0];
                emitter->axisY.y = -emitter->actor->axes[1][1];
                emitter->axisY.z = -emitter->actor->axes[1][2];
            }
            last = emitter->nextParticle;
            while (emitter->oldestParticle != last && emitter->oldestParticle->timeLeft <= 0.0f) {
                if (emitter->oldestParticle == emitter->lastParticle)
                    emitter->oldestParticle = emitter->firstParticle;
                else
                    emitter->oldestParticle++;
            }

            if (emitter->timeLeft > 0.0f) {
                float running = ((emitter->duration - emitter->timeLeft) - data->startDelay);
                int stepsDue;
                int spawn;              /* how many to make now */
                float distance;         /* from the camera */
                float share;            /* of them that is made at this distance */
                int end;                /* what madeCount is to be then */

                if (running >= 0.0f)
                    stepsDue = (int)(running * emitter->stepRate);
                else
                    stepsDue = -1;
                spawn = 0;
                distance = 0.0f;
                if (emitter->stepsDone < 0 && stepsDue >= 0) {
                    T3D_XYZ d;
                    d.x = emitter->position.x - eye.x;
                    d.y = emitter->position.y - eye.y;
                    d.z = emitter->position.z - eye.z;
                    distance = t3dFloatSqrt((d.x * d.x) + (d.y * d.y) + (d.z * d.z));
                    if (distance > data->fullCountDistance)
                        share = data->fullCountDistance / distance;
                    else
                        share = 1.0f;
                    if (share < emitter->minBeginShare)
                        share = emitter->minBeginShare;
                    spawn = (int)(emitter->beginCount * share);
                    emitter->stepsDone = 0;
                }
                if (emitter->stepsDone < stepsDue) {
                    int n;
                    if (distance == 0.0f) {
                        T3D_XYZ d;
                        d.x = emitter->position.x - eye.x;
                        d.y = emitter->position.y - eye.y;
                        d.z = emitter->position.z - eye.z;
                        distance = t3dFloatSqrt((d.x * d.x) + (d.y * d.y) + (d.z * d.z));
                    }
                    if (distance > data->fullCountDistance)
                        share = data->fullCountDistance / distance;
                    else
                        share = 1.0f;
                    if (share < emitter->minStepShare)
                        share = emitter->minStepShare;
                    n = (int)((stepsDue - emitter->stepsDone) * emitter->stepCount * share);
                    if (n > 0) {
                        spawn += n;
                        emitter->stepsDone = stepsDue;
                    }
                }
                switch (data->shape) {
                case 1:
                    perRing = spawn;
                    break;
                case 2:
                    if (spawn < 9) {         /* a few at a time: always the same circles, so that they still go round */
                        rings = 8;
                        perRing = 16;
                    } else {
                        if (spawn <= 18)
                            rings = 3;
                        else if (spawn <= 32)
                            rings = 4;
                        else if (spawn <= 72)
                            rings = 6;
                        else if (spawn <= 128)
                            rings = 8;
                        else if (spawn <= 200)
                            rings = 10;
                        else if (spawn <= 288)
                            rings = 12;
                        else if (spawn <= 512)
                            rings = 16;
                        else if (spawn <= 1152)
                            rings = 24;
                        else if (spawn <= 3200)
                            rings = 40;
                        else if (spawn <= 7200)
                            rings = 60;
                        else
                            rings = 100;
                        perRing = spawn / rings;
                    }
                    break;
                }

                end = spawn + emitter->madeCount;
                last = emitter->nextParticle;
                while (emitter->madeCount < end) {
                    last = last == emitter->lastParticle ? emitter->firstParticle : last + 1;
                    if (last != emitter->oldestParticle) {
                        EmitterParticle* q = emitter->nextParticle;     /* the new one */
                        q->position = emitter->position;
                        q->axisZ = emitter->axisZ;
                        q->axisX = emitter->axisX;
                        q->axisY = emitter->axisY;
                        if (data->offsetZ != 0.0f) {
                            q->position.x += data->offsetZ * q->axisZ.x;
                            q->position.y += data->offsetZ * q->axisZ.y;
                            q->position.z += data->offsetZ * q->axisZ.z;
                        }
                        if (data->offsetX != 0.0f) {
                            q->position.x += data->offsetX * q->axisX.x;
                            q->position.y += data->offsetX * q->axisX.y;
                            q->position.z += data->offsetX * q->axisX.z;
                        }
                        if (data->offsetY != 0.0f) {
                            q->position.x += data->offsetY * q->axisY.x;
                            q->position.y += data->offsetY * q->axisY.y;
                            q->position.z += data->offsetY * q->axisY.z;
                        }
                        if (data->tiltX != 0.0f) {
                            c = t3dFloatCosine(data->tiltX);
                            s = t3dFloatSine(data->tiltX);
                            T3D_XYZ newZ, newX;
                            newZ.x = (c * q->axisZ.x) + (s * q->axisX.x);
                            newZ.y = (c * q->axisZ.y) + (s * q->axisX.y);
                            newZ.z = (c * q->axisZ.z) + (s * q->axisX.z);
                            newX.x = (c * q->axisX.x) - (s * q->axisZ.x);
                            newX.y = (c * q->axisX.y) - (s * q->axisZ.y);
                            newX.z = (c * q->axisX.z) - (s * q->axisZ.z);
                            q->axisZ.x = newZ.x;
                            q->axisZ.y = newZ.y;
                            q->axisZ.z = newZ.z;
                            q->axisX.x = newX.x;
                            q->axisX.y = newX.y;
                            q->axisX.z = newX.z;
                        }
                        if (data->tiltY != 0.0f) {
                            c = t3dFloatCosine(data->tiltY);
                            s = t3dFloatSine(data->tiltY);
                            T3D_XYZ newZ, newY;
                            newZ.x = (c * q->axisZ.x) + (s * q->axisY.x);
                            newZ.y = (c * q->axisZ.y) + (s * q->axisY.y);
                            newZ.z = (c * q->axisZ.z) + (s * q->axisY.z);
                            newY.x = (c * q->axisY.x) - (s * q->axisZ.x);
                            newY.y = (c * q->axisY.y) - (s * q->axisZ.y);
                            newY.z = (c * q->axisY.z) - (s * q->axisZ.z);
                            q->axisZ.x = newZ.x;
                            q->axisZ.y = newZ.y;
                            q->axisZ.z = newZ.z;
                            q->axisY.x = newY.x;
                            q->axisY.y = newY.y;
                            q->axisY.z = newY.z;
                        }
                        switch (data->shape) {
                        case 0:
                            q->angle = 0.0f;
                            q->distance = 0.0f;
                            q->height = 0.0f;
                            break;
                        case 1: {
                            if (data->radius2 == 0.0f) {
                                q->angle = 512.0f / perRing * emitter->madeCount;
                                q->distance = data->radius;
                            } else {
                                float ang = 512.0f / perRing * emitter->madeCount;
                                float x = t3dFloatCosine(ang) * data->radius;
                                float y = t3dFloatSine(ang) * data->radius2;
                                int exact;
                                q->angle = t3dAngleArcTangentFloat(y, x, &exact);
                                q->distance = t3dFloatSqrt((x * x) + (y * y));
                            }
                            q->height = 0.0f;
                            break;
                        }
                        case 2: {
                            if (data->radius2 == 0.0f) {
                                q->angle = 512.0f / perRing * emitter->madeCount;
                                q->distance = data->radius;
                            } else {
                                float ang = 512.0f / perRing * emitter->madeCount;
                                float x = t3dFloatCosine(ang) * data->radius;
                                float y = t3dFloatSine(ang) * data->radius2;
                                int exact;
                                q->angle = t3dAngleArcTangentFloat(y, x, &exact);
                                q->distance = t3dFloatSqrt((x * x) + (y * y));
                            }
                            q->height = emitter->madeCount / perRing % rings * (data->height / rings) - data->height * 0.5f;
                            break;
                        }
                        case 3:
                            if (data->radius2 == 0.0f) {
                                q->angle = ((float)rand() / (float)RAND_MAX) * 512.0f;
                                q->distance = data->radius;
                            } else {
                                float ang = ((float)rand() / (float)RAND_MAX) * 512.0f;
                                float x = t3dFloatCosine(ang) * data->radius;
                                float y = t3dFloatSine(ang) * data->radius2;
                                int exact;
                                q->angle = t3dAngleArcTangentFloat(y, x, &exact);
                                q->distance = t3dFloatSqrt((x * x) + (y * y));
                            }
                            q->height = (((float)rand() / (float)RAND_MAX) - 0.5f) * data->height;
                            break;
                        case 4: {
                            float x, y, d;
                            int exact;
                            do {
                                x = (((float)rand() / (float)RAND_MAX) * 2.0f) - 1.0f;
                                y = (((float)rand() / (float)RAND_MAX) * 2.0f) - 1.0f;
                                d = (x * x) + (y * y);
                            } while (d > 1.0f);
                            if (data->radius2 == 0.0f) {
                                q->angle = t3dAngleArcTangentFloat(y, x, &exact);
                                q->distance = t3dFloatSqrt(d) * data->radius;
                            } else {
                                x = x * data->radius;
                                y = y * data->radius2;
                                q->angle = t3dAngleArcTangentFloat(y, x, &exact);
                                q->distance = t3dFloatSqrt((x * x) + (y * y));
                            }
                            q->height = 0.0f;
                            break;
                        }
                        case 5: {
                            float r = (((float)rand() / (float)RAND_MAX) * 2.0f) - 1.0f;
                            float s = t3dFloatSqrt(1.0f - (r * r));
                            if (data->radius2 == 0.0f) {
                                q->angle = ((float)rand() / (float)RAND_MAX) * 512.0f;
                                q->distance = s * data->radius;
                            } else {
                                float ang = ((float)rand() / (float)RAND_MAX) * 512.0f;
                                float x = t3dFloatCosine(ang) * data->radius;
                                float y = t3dFloatSine(ang) * data->radius2;
                                int exact;
                                q->angle = t3dAngleArcTangentFloat(y, x, &exact);
                                q->distance = t3dFloatSqrt((x * x) + (y * y)) * s;
                            }
                            if (data->height == 0.0f)
                                q->height = r * data->radius;
                            else
                                q->height = r * data->height;
                            break;
                        }
                        case 6: {
                            float a = (((float)rand() / (float)RAND_MAX) * 2.0f) - 1.0f;
                            float b = (((float)rand() / (float)RAND_MAX) * 2.0f) - 1.0f;
                            int face = (int)(((float)rand() / (float)RAND_MAX) * 6.0f);
                            float x, y, z;
                            int exact;
                            if (face == 0) {
                                x = -1.0f;
                                y = a;
                                z = b;
                            } else if (face == 1) {
                                x = 1.0f;
                                y = a;
                                z = b;
                            } else if (face == 2) {
                                x = a;
                                y = -1.0f;
                                z = b;
                            } else if (face == 3) {
                                x = a;
                                y = 1.0f;
                                z = b;
                            } else if (face == 4) {
                                x = a;
                                y = b;
                                z = -1.0f;
                            } else {
                                x = a;
                                y = b;
                                z = 1.0f;
                            }
                            x = x * data->radius;
                            if (data->radius2 == 0.0f)
                                y = y * data->radius;
                            else
                                y = y * data->radius2;
                            if (data->height == 0.0f)
                                z = z * data->radius;
                            else
                                z = z * data->height;
                            q->angle = t3dAngleArcTangentFloat(y, x, &exact);
                            q->distance = t3dFloatSqrt((x * x) + (y * y));
                            q->height = z;
                            break;
                        }
                        case 7:
                            if (data->radius2 == 0.0f) {
                                float r = ((float)rand() / (float)RAND_MAX);
                                q->angle = ((float)rand() / (float)RAND_MAX) * 512.0f;
                                q->distance = r * data->radius;
                                q->height = r * data->height;
                            } else {
                                float ang = ((float)rand() / (float)RAND_MAX) * 512.0f;
                                float x = t3dFloatCosine(ang) * data->radius;
                                float y = t3dFloatSine(ang) * data->radius2;
                                float r = ((float)rand() / (float)RAND_MAX);
                                int exact;
                                q->angle = t3dAngleArcTangentFloat(y, x, &exact);
                                q->distance = t3dFloatSqrt((x * x) + (y * y)) * r;
                                q->height = r * data->height;
                            }
                            break;
                        case 8: {
                            float ang = ((float)rand() / (float)RAND_MAX) * 512.0f;
                            float c = t3dFloatCosine(ang);
                            float s = t3dFloatSine(ang);
                            if (data->radius2 == 0.0f) {
                                q->angle = ((float)rand() / (float)RAND_MAX) * 512.0f;
                                q->distance = (c * data->height) + data->radius;
                            } else {
                                float ringAngle = ((float)rand() / (float)RAND_MAX) * 512.0f;
                                float x = t3dFloatCosine(ringAngle) * data->radius;
                                float y = t3dFloatSine(ringAngle) * data->radius2;
                                int exact;
                                q->angle = t3dAngleArcTangentFloat(y, x, &exact);
                                q->distance = t3dFloatSqrt((x * x) + (y * y)) + (c * data->height);
                            }
                            q->height = s * data->height;
                            break;
                        }
                        case 9:
                            if (data->radius2 == 0.0f) {
                                q->angle = ((float)rand() / (float)RAND_MAX) * 512.0f;
                                q->distance = data->radius;
                            } else {
                                float ang = ((float)rand() / (float)RAND_MAX) * 512.0f;
                                float x = t3dFloatCosine(ang) * data->radius;
                                float y = t3dFloatSine(ang) * data->radius2;
                                int exact;
                                q->angle = t3dAngleArcTangentFloat(y, x, &exact);
                                q->distance = t3dFloatSqrt((x * x) + (y * y));
                            }
                            q->height = 0.0f;
                            break;
                        }
                        q->outDistance = 1.0f;
                        q->outHeight = 0.0f;
                        if ((data->shape == 5 || data->shape == 6) && (q->distance != 0.0f || q->height != 0.0f)) {
                            float inv = t3dFloatInvSqrt_C((q->distance * q->distance) + (q->height * q->height));
                            q->outDistance = inv * q->distance;
                            q->outHeight = inv * q->height;
                        }
                        q->speedZ = ((data->speedZMax - data->speedZMin) * ((float)rand() / (float)RAND_MAX)) + data->speedZMin;
                        q->speedX = ((data->speedXMax - data->speedXMin) * ((float)rand() / (float)RAND_MAX)) + data->speedXMin;
                        q->speedY = ((data->speedYMax - data->speedYMin) * ((float)rand() / (float)RAND_MAX)) + data->speedYMin;
                        q->speedOut = ((data->speedOutMax - data->speedOutMin) * ((float)rand() / (float)RAND_MAX)) + data->speedOutMin;
                        q->speedAround = ((data->speedAroundMax - data->speedAroundMin) * ((float)rand() / (float)RAND_MAX)) + data->speedAroundMin;
                        q->fallSpeed = 0.0f;
                        if (data->particleLife >= 0.0f) {
                            q->life = data->particleLife;
                            q->timeLeft = data->particleLife;
                        } else {
                            q->life = emitter->timeLeft;
                            q->timeLeft = emitter->timeLeft;
                        }
                        emitter->nextParticle = last;
                        emitter->madeCount++;
                    } else
                        emitter->madeCount = end;
                }
            }

            p = emitter->oldestParticle;
            last = emitter->nextParticle;
            while (p != last) {
                p->speedZ += dt * data->accelZ;
                p->height += p->speedZ * dt;
                p->speedX += dt * data->accelX;
                if (p->speedX != 0.0f) {
                    float d = dt * p->speedX;
                    p->position.x += d * p->axisX.x;
                    p->position.y += d * p->axisX.y;
                    p->position.z += d * p->axisX.z;
                }
                p->speedY += dt * data->accelY;
                if (p->speedY != 0.0f) {
                    float d = dt * p->speedY;
                    p->position.x += d * p->axisY.x;
                    p->position.y += d * p->axisY.y;
                    p->position.z += d * p->axisY.z;
                }
                p->speedOut += dt * data->accelOut;
                if (p->speedOut != 0.0f) {
                    float d = dt * p->speedOut;
                    p->distance += d * p->outDistance;
                    p->height += d * p->outHeight;
                }
                p->speedAround += dt * data->accelAround;
                p->angle += p->speedAround * dt;
                p->fallSpeed += dt * data->gravity;
                p->position.z -= p->fallSpeed * dt;
                p->position.x += dt * data->drift;

                if (data->followEmitter == 1 && (emitter->dag != NULL || emitter->actor != NULL)) {
                    p->position = emitter->position;
                    p->axisZ = emitter->axisZ;
                    p->axisX = emitter->axisX;
                    p->axisY = emitter->axisY;
                    if (data->offsetZ != 0.0f) {
                        p->position.x += data->offsetZ * p->axisZ.x;
                        p->position.y += data->offsetZ * p->axisZ.y;
                        p->position.z += data->offsetZ * p->axisZ.z;
                    }
                    if (data->offsetX != 0.0f) {
                        p->position.x += data->offsetX * p->axisX.x;
                        p->position.y += data->offsetX * p->axisX.y;
                        p->position.z += data->offsetX * p->axisX.z;
                    }
                    if (data->offsetY != 0.0f) {
                        p->position.x += data->offsetY * p->axisY.x;
                        p->position.y += data->offsetY * p->axisY.y;
                        p->position.z += data->offsetY * p->axisY.z;
                    }
                    if (data->tiltX != 0.0f) {
                        c = t3dFloatCosine(data->tiltX);
                        s = t3dFloatSine(data->tiltX);
                        T3D_XYZ newZ, newX;
                        newZ.x = (c * p->axisZ.x) + (s * p->axisX.x);
                        newZ.y = (c * p->axisZ.y) + (s * p->axisX.y);
                        newZ.z = (c * p->axisZ.z) + (s * p->axisX.z);
                        newX.x = (c * p->axisX.x) - (s * p->axisZ.x);
                        newX.y = (c * p->axisX.y) - (s * p->axisZ.y);
                        newX.z = (c * p->axisX.z) - (s * p->axisZ.z);
                        p->axisZ.x = newZ.x;
                        p->axisZ.y = newZ.y;
                        p->axisZ.z = newZ.z;
                        p->axisX.x = newX.x;
                        p->axisX.y = newX.y;
                        p->axisX.z = newX.z;
                    }
                    if (data->tiltY != 0.0f) {
                        c = t3dFloatCosine(data->tiltY);
                        s = t3dFloatSine(data->tiltY);
                        T3D_XYZ newZ, newY;
                        newZ.x = (c * p->axisZ.x) + (s * p->axisY.x);
                        newZ.y = (c * p->axisZ.y) + (s * p->axisY.y);
                        newZ.z = (c * p->axisZ.z) + (s * p->axisY.z);
                        newY.x = (c * p->axisY.x) - (s * p->axisZ.x);
                        newY.y = (c * p->axisY.y) - (s * p->axisZ.y);
                        newY.z = (c * p->axisY.z) - (s * p->axisZ.z);
                        p->axisZ.x = newZ.x;
                        p->axisZ.y = newZ.y;
                        p->axisZ.z = newZ.z;
                        p->axisY.x = newY.x;
                        p->axisY.y = newY.y;
                        p->axisY.z = newY.z;
                    }
                }

                if (p->distance >= 0.0f) {
                    float h = p->height;                                /* how far along axisZ, axisX (a) and axisY (b) */
                    float a = t3dFloatCosine(p->angle) * p->distance;
                    float b = t3dFloatSine(p->angle) * p->distance;
                    T3D_XYZ v = p->position;                            /* its middle, in the world */
                    T3D_XYZ inView;
                    T3D_XYZ endInView;
                    T3D_XYZ d;

                    v.x += h * p->axisZ.x;
                    v.y += h * p->axisZ.y;
                    v.z += h * p->axisZ.z;
                    v.x += a * p->axisX.x;
                    v.y += a * p->axisX.y;
                    v.z += a * p->axisX.z;
                    v.x += b * p->axisY.x;
                    v.y += b * p->axisY.y;
                    v.z += b * p->axisY.z;
                    d.x = v.x - eye.x;
                    d.y = v.y - eye.y;
                    d.z = v.z - eye.z;
                    inView.x = (d.x * toView[0][0]) + (d.y * toView[0][1]) + (d.z * toView[0][2]);
                    inView.y = (d.x * toView[1][0]) + (d.y * toView[1][1]) + (d.z * toView[1][2]);
                    inView.z = ((d.x * toView[2][0]) + (d.y * toView[2][1]) + (d.z * toView[2][2])) - data->depthOffset;
                    if (data->alongAxis == 1) {
                        T3D_XYZ w = v;                                  /* its end */
                        T3D_XYZ d;
                        w.x += data->size * p->axisZ.x;
                        w.y += data->size * p->axisZ.y;
                        w.z += data->size * p->axisZ.z;
                        d.x = w.x - eye.x;
                        d.y = w.y - eye.y;
                        d.z = w.z - eye.z;
                        endInView.x = (d.x * toView[0][0]) + (d.y * toView[0][1]) + (d.z * toView[0][2]);
                        endInView.y = (d.x * toView[1][0]) + (d.y * toView[1][1]) + (d.z * toView[1][2]);
                        endInView.z = ((d.x * toView[2][0]) + (d.y * toView[2][1]) + (d.z * toView[2][2])) - data->depthOffset;
                    } else
                        endInView.z = inView.z;
                    if (inView.z >= nearClipPlane && inView.z <= farPlane && endInView.z >= nearClipPlane && endInView.z <= farPlane) {
                        float inv = 1.0f / inView.z;
                        T3D_XYZ scr;
                        scr.x = inView.x * focal * inv + centerX;
                        scr.y = centerY - inView.y * focal * inv;
                        scr.z = zScale - zScale * nearPlane * inv;
                        float age = p->life - p->timeLeft;
                        float size = 1.0f;
                        /* on the screen, from its middle to the middle of its right side (ax, ay) and of its upper side (px, py);
                           half: half its width, len: how long ax, ay is */
                        float ax, ay, px, py, half, len;

                        if (age < data->growTime)
                            size = age * invGrowTime;
                        if (p->timeLeft < data->shrinkTime)
                            size *= p->timeLeft * invShrinkTime;
                        if (data->alongAxis == 1) {
                            float endInv = 1.0f / endInView.z;
                            T3D_XYZ endScr;
                            float k;
                            endScr.x = endInView.x * focal * endInv + centerX;
                            endScr.y = centerY - endInView.y * focal * endInv;
                            ax = endScr.x - scr.x;
                            ay = endScr.y - scr.y;
                            half = size * 0.5f * data->size * focal * inv;
                            len = t3dFloatSqrt(ax * ax + ay * ay);
                            k = half / len;
                            px = k * ay;
                            py = -k * ax;
                        } else {
                            len = half = size * 0.5f * data->size * focal * inv;
                            ax = half;
                            ay = 0.0f;
                            px = 0.0f;
                            py = -half;
                        }
                        if (len >= 0.75f && half >= 0.75f && scr.x + len >= left && scr.x - len <= right && scr.y + half >= top
                            && scr.y - half <= bottom) {
                            float x0, y0, x1, y1, x2, y2, x3, y3;
                            float alpha;
                            int ai;                             /* the alpha, 0 to 255 */
                            int r, g, bl;
                            D3DCOLOR color;
                            float u0, u1, v0, v1;
                            int frame;

                            if (data->spinSpeed != 0.0f) {
                                float ang = age * data->spinSpeed;
                                c = t3dFloatCosine(ang);
                                s = t3dFloatSine(ang);
                                float turnedAy;
                                float turnedPy;
                                turnedAy = ax * s + ay * c;
                                turnedPy = px * s + py * c;
                                ax = ax * c - ay * s;
                                ay = turnedAy;
                                px = px * c - py * s;
                                py = turnedPy;
                            }
                            x0 = scr.x - ax + px;
                            y0 = scr.y - ay + py;
                            x1 = scr.x + ax + px;
                            y1 = scr.y + ay + py;
                            x2 = scr.x + ax - px;
                            y2 = scr.y + ay - py;
                            x3 = scr.x - ax - px;
                            y3 = scr.y - ay - py;
                            alpha = 1.0f;
                            if (age < data->fadeInTime)
                                alpha = age * invFadeInTime;
                            if (p->timeLeft < data->fadeOutTime)
                                alpha *= p->timeLeft * invFadeOutTime;
                            if (alpha > data->maxAlpha)
                                alpha = data->maxAlpha;
                            convertFloatToInt(alpha * emitter->strength * 255.0f, &ai);
                            if (constColor) {
                                r = data->startRed;
                                g = data->startGreen;
                                bl = data->startBlue;
                            } else {
                                float f = age / p->life;        /* how much of its life is over */
                                float dr = ((float)data->endRed - data->startRed) * f;
                                float dg = ((float)data->endGreen - data->startGreen) * f;
                                float db = ((float)data->endBlue - data->startBlue) * f;
                                int ri, gi, bi;
                                convertFloatToInt(dr, &ri);
                                convertFloatToInt(dg, &gi);
                                convertFloatToInt(db, &bi);
                                r = data->startRed + ri;
                                g = data->startGreen + gi;
                                bl = data->startBlue + bi;
                            }
                            color = (ai << 24) | (r << 16) | (g << 8) | bl;
                            if (data->frameCount == 16) {
                                convertFloatToInt(age * data->frameRate, &frame);
                                frame %= 16;
                                u0 = frame % 4 * 0.25f;
                                u1 = u0 + 0.25f;
                                v0 = frame / 4 * 0.25f;
                                v1 = v0 + 0.25f;
                            } else if (data->frameCount == 4) {
                                convertFloatToInt(age * data->frameRate, &frame);
                                frame %= 4;
                                u0 = frame % 2 * 0.5f;
                                u1 = u0 + 0.5f;
                                v0 = frame / 2 * 0.5f;
                                v1 = v0 + 0.5f;
                            } else {
                                u0 = 0.0f;
                                u1 = 1.0f;
                                v0 = 0.0f;
                                v1 = 1.0f;
                            }
                            vertices->x = x0;
                            vertices->y = y0;
                            vertices->z = scr.z;
                            vertices->rhw = inv;
                            vertices->color = color;
                            vertices->specular = 0;
                            vertices->tu = u0;
                            vertices->tv = v0;
                            vertices++;
                            vertices->x = x1;
                            vertices->y = y1;
                            vertices->z = scr.z;
                            vertices->rhw = inv;
                            vertices->color = color;
                            vertices->specular = 0;
                            vertices->tu = u1;
                            vertices->tv = v0;
                            vertices++;
                            vertices->x = x2;
                            vertices->y = y2;
                            vertices->z = scr.z;
                            vertices->rhw = inv;
                            vertices->color = color;
                            vertices->specular = 0;
                            vertices->tu = u1;
                            vertices->tv = v1;
                            vertices++;
                            vertices->x = x0;
                            vertices->y = y0;
                            vertices->z = scr.z;
                            vertices->rhw = inv;
                            vertices->color = color;
                            vertices->specular = 0;
                            vertices->tu = u0;
                            vertices->tv = v0;
                            vertices++;
                            vertices->x = x2;
                            vertices->y = y2;
                            vertices->z = scr.z;
                            vertices->rhw = inv;
                            vertices->color = color;
                            vertices->specular = 0;
                            vertices->tu = u1;
                            vertices->tv = v1;
                            vertices++;
                            vertices->x = x3;
                            vertices->y = y3;
                            vertices->z = scr.z;
                            vertices->rhw = inv;
                            vertices->color = color;
                            vertices->specular = 0;
                            vertices->tu = u0;
                            vertices->tv = v1;
                            vertices++;
                            vertexCount += 6;
                            triCount += 2;
                        }
                    }
                }
                p->timeLeft -= dt;
                if (p == emitter->lastParticle)
                    p = emitter->firstParticle;
                else
                    p++;
                if (vertexCount > 15976) {      /* of 16000 (CreateBuffers 0x100588f0) */
                    def->triangleCount = triCount;
                    if (vertexBuffer->Unlock() < 0) {
                        stfdebug("IDirect3DVertexBuffer8::Unlock() failed to unlock vertex buffer for particle system.\n");
                        goto done;
                    }
                    if (Render() < 0) {
                        stfdebug("CParticleSystem::Render() failed.\n");
                        goto done;
                    }
                    if (vertexBuffer->Lock(0, 0, (BYTE**)&vertices, D3DLOCK_DISCARD) < 0) {
                        stfdebug("IDirect3DVertexBuffer8::Lock() failed to lock vertex buffer for particle system.\n");
                        goto done;
                    }
                    vertexCount = 0;
                    triCount = 0;
                    for (j = 0; j < emitterDefCount; j++) {
                        emitterDefs[j]->firstVertex = 0;
                        emitterDefs[j]->triangleCount = 0;
                    }
                }
            }
            emitter->timeLeft -= dt;
            prev = emitter;
        }
        def->triangleCount = triCount;
    }
    if (vertexBuffer->Unlock() < 0) {
        stfdebug("IDirect3DVertexBuffer8::Unlock() failed to unlock vertex buffer for particle system.\n");
        goto done;
    }
    result = 0;
done:
    return result;
}
