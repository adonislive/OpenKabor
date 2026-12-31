// COMPILE_FLAGS: /O2
/* 0x1005b160 t3dPaintParticleCloud: brings a particle cloud up to date and draws it. Gives 0 when it got as far as drawing, else 1.
   - What the cloud follows comes first: an actor, or a part of a hierarchical sprite and the actor that sprite is on. When the sprite is on
     no actor, or the part is at x 1, y 1 with a scale below 0.05, nothing is done.
   - With flag 0x40000 a cloud farther away than 77 (at density 1.0) gets fewer particles, which are slower and live longer, the more the
     farther it is. Past a limit it is not drawn at all: half the depth of the view (at most 600) plus 60 for each second its particles live,
     and never more than the depth of the view.
   - The cloud and its two children get the time and the camera's place, and t3dUpdateParticleCloud 0x1005d190 moves the cloud's particles on.
     With flag 1, once it has stopped and has no particle left, it is destroyed; its children then stop and get flag 1 too.
   - It is not drawn with flag 0x20000 while its actor is out of sight, and with flag 0x200 while its bounds are.
   - With flag 0x8000 or 0x4000 the particles are counted from what the cloud follows and go through its matrix, else they are in the world.
   - Each particle is drawn by the kind in the definition: 1 a point; 2 a line, back along the way it came in the last 0.025 seconds; 3 a blit
     sprite, which faces the view; 4 a square that lies flat in the world, in the ambient light, and grows from nothing to twice the scale.
   The DLL's own mistakes: for a cloud that goes through a matrix the ball for flag 0x200 is worked out from max minus max, not max minus
   min, and as 1 / its root, so it is without end and the cloud is always drawn. And the squares of kind 4 take x and y from the particle
   without the matrix, so in such a cloud they are in the wrong place.
   The brackets round the products are part of the match. */
#include "T3ddev.h"
extern "C" {
#include "Pcloud.h"
#include "Hsprite.h"
}

extern "C" {
extern float (*t3dFloatInvSqrt)(float x);                                                  /* 0x10a50f50: t3dFloatInvSqrt in the Mac symbols */
int t3dDPVSIsActorVisible(T3D_ACTORINSTANCE* actor);                                       /* 0x100802a0 */
int _t3dClipWorldSpaceSpherical(Frustum* frustum, T3D_XYZ* center, float radius);          /* 0x10043480 */
int _t3dClipWorldSpaceAxial(Frustum* frustum, T3D_XYZ* least, T3D_XYZ* greatest);                  /* 0x10043540 */
int _t3dRenderBlitSprite(BlitSprite* sprite, T3D_WORLD* world, T3D_RENDERCONTEXT* context,
                             T3D_RENDERINFO* renderInfo, T3D_XYZ* place, float angle, float scale);      /* 0x10041430 */
int t3dDeferLine1(T3D_RENDERCONTEXT* context, T3D_XYZ* a, T3D_XYZ* b, unsigned int flags);       /* 0x10066280 */
int t3dCalculateAccurateCoefficientsFromHeadingPitchRoll(float heading, float pitch, float roll, float m[3][3]);  /* 0x1007c7d0 */
}

/* a particle's place: through the matrix of what the cloud follows, or as it is */
#define PARTICLE_PLACE() \
    if (local) { \
        px = p->pos.x; \
        py = p->pos.y; \
        pz = p->pos.z; \
        pos.x = px * matrix[0][0] + py * matrix[1][0] + pz * matrix[2][0] + matrix[3][0]; \
        pos.y = px * matrix[0][1] + py * matrix[1][1] + pz * matrix[2][1] + matrix[3][1]; \
        pos.z = px * matrix[0][2] + py * matrix[1][2] + pz * matrix[2][2] + matrix[3][2]; \
    } else \
        pos = p->pos;

/* from the world to the camera's directions */
#define TO_EYE(e, v) \
    e.x = (v.x * context->worldToClipX[0]) + (v.y * context->worldToClipX[1]) + (v.z * context->worldToClipX[2]); \
    e.y = (v.x * context->worldToClipY[0]) + (v.y * context->worldToClipY[1]) + (v.z * context->worldToClipY[2]); \
    e.z = (v.x * context->worldToEye[0][2]) + (v.y * context->worldToEye[1][2]) + (v.z * context->worldToEye[2][2]);

extern "C" int __cdecl t3dPaintParticleCloud(T3D_WORLD* world, T3D_RENDERCONTEXT* context, T3D_PARTICLECLOUDINSTANCE** pcloud)
{
    T3D_PARTICLECLOUDINSTANCE* cloud = *pcloud;
    T3D_PARTICLECLOUDINSTANCE* child;
    T3D_DAG* dag = NULL;
    T3D_ACTORINSTANCE* actor = NULL;
    T3D_HIERARCHICALSPRITEINSTANCE* hs;
    PCloudDef* definition;
    float life, x, y, z, distanceSquared, fullDetailSquared, factor, inverseFactor, lifeReach, halfDepth, limit;
    float scale, maxRadius, lifeShare, halfSide, zx, zy, zz, radius;
    int local;
    float matrix[4][3];
    T3D_XYZ pos;
    float px, py, pz;
    T3D_XYZ eye, eyeEnd;
    T3D_RGB color;
    T3D_RENDERINFO renderInfo;
    SimpleSprite* sprite;
    SimpleSpriteDefinition* sdef;
    T3DPoint* pt;
    T3D_PARTICLE* p;
    int index, alpha, red, green, blue, clip, ret, spawnRate;
    unsigned int method, flags, span;

    local = 0;
    if (cloud == NULL)
        return 1;
    if (cloud->base.spawn.object != NULL) {
        switch (cloud->base.spawn.object->type) {
        case 0x3b:
            dag = (T3D_DAG*)cloud->base.spawn.object;
            if (dag->frameTransform.position.x == 1.0f && dag->frameTransform.position.y == 1.0f && dag->frameTransform.scale < 0.05f)
                return 1;
            if ((cloud->base.flags & 0x8000) && dag->parent != NULL)
                dag = dag->parent;
            hs = dag->hierarchicalSprite;
            while (hs->parentDag != NULL)
                hs = hs->parentDag->hierarchicalSprite;
            if (hs->actor != NULL)
                actor = (T3D_ACTORINSTANCE*)hs->actor;
            if (actor == NULL)
                return 1;
            break;
        case 0x18:
            actor = (T3D_ACTORINSTANCE*)cloud->base.spawn.object;
            break;
        }
    }

    life = (float)cloud->base.lifespan;
    if (life < 3500.0f || (cloud->base.flags & 0x40000)) {
        x = -context->minusCameraX;
        y = -context->minusCameraY;
        z = -context->minusCameraZ;
        if (actor != NULL) {
            x -= actor->location.position.x;
            y -= actor->location.position.y;
            z -= actor->location.position.z;
        } else {
            x -= cloud->base.spawn.xyz.x;
            y -= cloud->base.spawn.xyz.y;
            z -= cloud->base.spawn.xyz.z;
        }
        flags = cloud->base.flags;
        distanceSquared = (x * x) + (y * y) + (z * z);
        if (flags & 0x40000) {
            fullDetailSquared = g_fPCloudDensityMultiplier * 6000.0f;
            definition = cloud->definition;
            spawnRate = definition->base.spawnRate;
            if (distanceSquared > fullDetailSquared) {
                factor = 1.0f / (fullDetailSquared / distanceSquared);
                cloud->base.spawnRate = (unsigned int)(spawnRate * (1.0f / g_fPCloudDensityMultiplier) * factor);
                cloud->base.lifespan = (unsigned int)((unsigned int)definition->base.lifespan * factor);
                inverseFactor = 1.0f / factor;
                cloud->base.velocityScale = inverseFactor * definition->base.velocityScale;
                cloud->base.maxLiveCount = (int)(definition->base.count * g_fPCloudDensityMultiplier * inverseFactor) + 1;
                if ((unsigned int)cloud->base.maxLiveCount > definition->base.count * g_fPCloudDensityMultiplier)
                    cloud->base.maxLiveCount = (int)(definition->base.count * g_fPCloudDensityMultiplier);
            } else {
                cloud->base.spawnRate = (unsigned int)(spawnRate * (1.0f / g_fPCloudDensityMultiplier));
                cloud->base.lifespan = definition->base.lifespan;
                cloud->base.velocityScale = (definition->base.velocityScale);
                cloud->base.maxLiveCount = (int)(definition->base.count * g_fPCloudDensityMultiplier);
            }
            lifeReach = (life / 1000.0f) * 60.0f;
            halfDepth = context->farZ * 0.5f;
            if (halfDepth > 600.0f)
                halfDepth = 600.0f;
            limit = lifeReach + halfDepth;
            if (limit > context->farZ)
                limit = context->farZ;
            if (distanceSquared > limit * limit) {
                cloud->base.lastUpdateTime = 0;
                return 1;
            }
        }
    }

    cloud->base.currentTime = world->time;
    cloud->base.minusCameraPos.x = context->minusCameraX;
    cloud->base.minusCameraPos.y = context->minusCameraY;
    cloud->base.minusCameraPos.z = context->minusCameraZ;
    cloud->worldInfo.world = world;
    cloud->worldInfo.context = context;
    child = cloud->childInstance;
    if (child != NULL) {
        child->base.currentTime = world->time;
        child->base.minusCameraPos.x = context->minusCameraX;
        child->base.minusCameraPos.y = context->minusCameraY;
        child->base.minusCameraPos.z = context->minusCameraZ;
        child->worldInfo.world = world;
        child->worldInfo.context = context;
    }
    child = cloud->childInstance2;
    if (child != NULL) {
        child->base.currentTime = world->time;
        child->base.minusCameraPos.x = context->minusCameraX;
        child->base.minusCameraPos.y = context->minusCameraY;
        child->base.minusCameraPos.z = context->minusCameraZ;
        child->worldInfo.world = world;
        child->worldInfo.context = context;
    }

    t3dUpdateParticleCloud(&cloud->base);
    if ((cloud->base.flags & 1) && cloud->base.liveCount == 0 && cloud->base.stopTime != 0
        && cloud->base.stopTime <= cloud->base.currentTime) {
        child = cloud->childInstance;
        if (child != NULL) {
            child->base.flags |= 1;
            child->base.stopTime = world->time;
        }
        child = cloud->childInstance2;
        if (child != NULL) {
            child->base.flags |= 1;
            child->base.stopTime = world->time;
        }
        t3dDestroyParticleCloud(world, pcloud);
        return 1;
    }
    if ((cloud->base.flags & 0x20000) && actor != NULL && !t3dDPVSIsActorVisible(actor))
        return 1;

    scale = cloud->base.spawnScale;
    if (((cloud->base.flags & 0x8000) || (cloud->base.flags & 0x4000)) && cloud->base.spawn.object != NULL) {
        t3dEvaluateInheritedXYZ(&cloud->base, &cloud->base.spawn);
        if (cloud->base.flags & 0x200) {
            x = cloud->base.max.x - cloud->base.max.x;
            y = cloud->base.max.y - cloud->base.max.y;
            z = cloud->base.max.z - cloud->base.max.z;
            radius = t3dFloatInvSqrt((x * x) + (y * y) + (z * z));
            if (_t3dClipWorldSpaceSpherical(&context->frustum, &cloud->base.spawn.xyz, radius) == -1)
                return 1;
        }
        local = 1;
        if (dag != NULL && actor != NULL) {
            matrix[0][0] = dag->objectToWorld[0][0];
            matrix[0][1] = dag->objectToWorld[0][1];
            matrix[0][2] = dag->objectToWorld[0][2];
            matrix[1][0] = dag->objectToWorld[1][0];
            matrix[1][1] = dag->objectToWorld[1][1];
            matrix[1][2] = dag->objectToWorld[1][2];
            matrix[2][0] = dag->objectToWorld[2][0];
            matrix[2][1] = dag->objectToWorld[2][1];
            matrix[2][2] = dag->objectToWorld[2][2];
            matrix[3][0] = dag->position.x;
            matrix[3][1] = dag->position.y;
            matrix[3][2] = dag->position.z;
            scale *= dag->frameTransform.scale * actor->scaleFactor;
        } else if (actor != NULL) {
            t3dCalculateAccurateCoefficientsFromHeadingPitchRoll(actor->location.heading, actor->location.pitch, actor->location.roll, matrix);
            matrix[3][0] = actor->location.position.x;
            matrix[3][1] = actor->location.position.y;
            matrix[3][2] = actor->location.position.z;
            scale *= actor->scaleFactor;
        }
    } else {
        if ((cloud->base.flags & 0x200)
            && _t3dClipWorldSpaceAxial(&context->frustum, &cloud->base.min, &cloud->base.max) == -1)
            return 1;
        if ((cloud->base.flags & 0x10000) && cloud->base.spawn.object != NULL) {
            if (dag != NULL && actor != NULL) {
                scale *= dag->frameTransform.scale * actor->scaleFactor;
            } else if (actor != NULL)
                scale *= actor->scaleFactor;
        }
    }

    switch (cloud->base.definition->particleType) {
    case 1:     /* points */
        for (index = cloud->base.liveHead; index != -1; ) {
            p = &cloud->base.particles[index];
            index = p->next;
            PARTICLE_PLACE();
            if (cloud->base.flags & 0x80) {
                pos.x += brownian_table[p->brownian].x;
                pos.y += brownian_table[p->brownian].y;
                pos.z += brownian_table[p->brownian].z;
            }
            pos.x += context->minusCameraX;
            pos.y += context->minusCameraY;
            pos.z += context->minusCameraZ;
            TO_EYE(eye, pos);
            if (cloud->base.flags & 0x100) {
                span = p->deathTime - p->birthTime;
                if (span == 0)
                    alpha = 0;
                else
                    alpha = 0xff - (world->time - p->birthTime) * 0xff / span;
            } else
                alpha = 0x80;
            color = cloud->base.color;
            color.a = (unsigned char)alpha;
            t3dDeferPoint(context, &eye, &color, 0x11b0007);
        }
        break;
    case 2:     /* lines, back along the velocity */
        for (index = cloud->base.liveHead; index != -1; ) {
            p = &cloud->base.particles[index];
            index = p->next;
            PARTICLE_PLACE();
            if (cloud->base.flags & 0x80) {
                pos.x += brownian_table[p->brownian].x;
                pos.y += brownian_table[p->brownian].y;
                pos.z += brownian_table[p->brownian].z;
            }
            pos.x += context->minusCameraX;
            pos.y += context->minusCameraY;
            pos.z += context->minusCameraZ;
            TO_EYE(eye, pos);
            pos.x -= p->vel.x * 0.025f;
            pos.y -= p->vel.y * 0.025f;
            pos.z -= p->vel.z * 0.025f;
            TO_EYE(eyeEnd, pos);
            t3dDeferLine1(context, &eye, &eyeEnd, 0x11b0007);
        }
        break;
    case 3:     /* blit sprites */
        if (cloud->blitSprite == NULL)
            break;
        sprite = (SimpleSprite*)cloud->blitSprite->simpleSprite;
        sdef = sprite->definition;
        sprite->nextUpdateTime = world->time;
        method = cloud->blitSprite->renderMethod;
        if (method & 0x80000000)
            method = context->userDefinedRenderMethods[method & 0x7fffffff];
        renderInfo.flags = 1;
        if (method & 0x1000000)
            renderInfo.kind = (method & 0x100000) ? 3 : 2;
        else
            renderInfo.kind = 2;
        renderInfo.color = cloud->base.color;
        if (cloud->blitSprite == NULL)
            break;
        for (index = cloud->base.liveHead; index != -1; ) {
            p = &cloud->base.particles[index];
            index = p->next;
            PARTICLE_PLACE();
            if (cloud->base.flags & 0x80) {
                pos.x += brownian_table[p->brownian].x;
                pos.y += brownian_table[p->brownian].y;
                pos.z += brownian_table[p->brownian].z;
                p->brownian = (p->brownian + 1) & 0x1f;
            }
            if (cloud->base.flags & 0x100) {
                span = p->deathTime - p->birthTime;
                if (span == 0)
                    renderInfo.alpha = 0;
                else
                    renderInfo.alpha = 0xff - (unsigned char)((world->time - p->birthTime) * 0xff / span);
            } else
                renderInfo.alpha = 0x80;
            sprite->currentFrame = p->frame;
            sprite->currentBMInfo = sdef->bmInfoList[sprite->currentFrame];
            _t3dRenderBlitSprite(cloud->blitSprite, world, context, &renderInfo, &pos, 0.0f, scale);
            g_iNumPCloudSprites++;
        }
        break;
    case 4:     /* squares that lie flat in the world and grow */
        if (cloud->blitSprite == NULL)
            break;
        sprite = (SimpleSprite*)cloud->blitSprite->simpleSprite;
        if (sprite == NULL)
            break;
        sdef = sprite->definition;
        sprite->nextUpdateTime = world->time;
        method = cloud->blitSprite->renderMethod;
        if (method & 0x80000000)
            method = context->userDefinedRenderMethods[method & 0x7fffffff];
        renderInfo.flags = 1;
        if (method & 0x1000000)
            renderInfo.kind = (method & 0x100000) ? 3 : 2;
        else
            renderInfo.kind = 2;
        renderInfo.color = cloud->base.color;
        flags = method | 0x40000000;
        convertFloatToInt(context->ambientRed * 255.0f, &red);
        convertFloatToInt(context->ambientGreen * 255.0f, &green);
        convertFloatToInt(context->ambientBlue * 255.0f, &blue);
        if (red > 255)
            red = 255;
        else if (red < 0)
            red = 0;
        if (green > 255)
            green = 255;
        else if (green < 0)
            green = 0;
        if (blue > 255)
            blue = 255;
        else if (blue < 0)
            blue = 0;
        if (cloud->blitSprite == NULL)
            break;
        index = cloud->base.liveHead;
        if (index == -1)
            break;
        maxRadius = scale * 1.414214f;
        do {
            p = &cloud->base.particles[index];
            index = p->next;
            PARTICLE_PLACE();
            clip = _t3dClipWorldSpaceSpherical(&context->frustum, &pos, maxRadius);
            if (clip == -1)
                continue;
            context->clipFlags = clip;
            lifeShare = (float)(world->time - p->birthTime) / (float)(p->deathTime - p->birthTime);
            if (cloud->base.flags & 0x100)
                convertFloatToInt((1.0f - lifeShare) * 255.0f, &alpha);
            else
                alpha = 0x80;
            renderInfo.alpha = (unsigned char)alpha;
            sprite->currentFrame = p->frame;
            sprite->currentBMInfo = sdef->bmInfoList[sprite->currentFrame];
            halfSide = lifeShare * scale;
            pt = context->clipVertA;
            pos.x += context->minusCameraX;
            pos.y += context->minusCameraY;
            pos.z += context->minusCameraZ;
            /* the share of z in the three: the same for all four corners */
            zx = (pos.z * context->worldToClipX[2]);
            zy = (pos.z * context->worldToClipY[2]);
            zz = (pos.z * context->worldToEye[2][2]);
            if (pos.z < 0.0f) {
                pos.x = p->pos.x - halfSide + context->minusCameraX;
                pos.y = p->pos.y - halfSide + context->minusCameraY;
                pt->x = (pos.x * context->worldToClipX[0]) + (pos.y * context->worldToClipX[1]) + zx;
                pt->y = (pos.x * context->worldToClipY[0]) + (pos.y * context->worldToClipY[1]) + zy;
                pt->z = (pos.x * context->worldToEye[0][2]) + (pos.y * context->worldToEye[1][2]) + zz;
                pt->r = red;
                pt->g = green;
                pt->b = blue;
                pt->u = 0.0f;
                pt->v = 0.0f;
                pt++;
                pos.x = p->pos.x - halfSide + context->minusCameraX;
                pos.y = halfSide + p->pos.y + context->minusCameraY;
                pt->x = (pos.x * context->worldToClipX[0]) + (pos.y * context->worldToClipX[1]) + zx;
                pt->y = (pos.x * context->worldToClipY[0]) + (pos.y * context->worldToClipY[1]) + zy;
                pt->z = (pos.x * context->worldToEye[0][2]) + (pos.y * context->worldToEye[1][2]) + zz;
                pt->r = red;
                pt->g = green;
                pt->b = blue;
                pt->u = 1.0f;
                pt->v = 0.0f;
                pt++;
                pos.x = halfSide + p->pos.x + context->minusCameraX;
                pos.y = halfSide + p->pos.y + context->minusCameraY;
                pt->x = (pos.x * context->worldToClipX[0]) + (pos.y * context->worldToClipX[1]) + zx;
                pt->y = (pos.x * context->worldToClipY[0]) + (pos.y * context->worldToClipY[1]) + zy;
                pt->z = (pos.x * context->worldToEye[0][2]) + (pos.y * context->worldToEye[1][2]) + zz;
                pt->r = red;
                pt->g = green;
                pt->b = blue;
                pt->u = 1.0f;
                pt->v = 1.0f;
                pt++;
                pos.x = halfSide + p->pos.x + context->minusCameraX;
                pos.y = p->pos.y - halfSide + context->minusCameraY;
                pt->x = (pos.x * context->worldToClipX[0]) + (pos.y * context->worldToClipX[1]) + zx;
                pt->y = (pos.x * context->worldToClipY[0]) + (pos.y * context->worldToClipY[1]) + zy;
                pt->z = (pos.x * context->worldToEye[0][2]) + (pos.y * context->worldToEye[1][2]) + zz;
                pt->r = red;
                pt->g = green;
                pt->b = blue;
                pt->u = 0.0f;
                pt->v = 1.0f;
            } else {
                pos.x = halfSide + p->pos.x + context->minusCameraX;
                pos.y = p->pos.y - halfSide + context->minusCameraY;
                pt->x = (pos.x * context->worldToClipX[0]) + (pos.y * context->worldToClipX[1]) + zx;
                pt->y = (pos.x * context->worldToClipY[0]) + (pos.y * context->worldToClipY[1]) + zy;
                pt->z = (pos.x * context->worldToEye[0][2]) + (pos.y * context->worldToEye[1][2]) + zz;
                pt->r = red;
                pt->g = green;
                pt->b = blue;
                pt->u = 0.0f;
                pt->v = 1.0f;
                pt++;
                pos.x = halfSide + p->pos.x + context->minusCameraX;
                pos.y = halfSide + p->pos.y + context->minusCameraY;
                pt->x = (pos.x * context->worldToClipX[0]) + (pos.y * context->worldToClipX[1]) + zx;
                pt->y = (pos.x * context->worldToClipY[0]) + (pos.y * context->worldToClipY[1]) + zy;
                pt->z = (pos.x * context->worldToEye[0][2]) + (pos.y * context->worldToEye[1][2]) + zz;
                pt->r = red;
                pt->g = green;
                pt->b = blue;
                pt->u = 1.0f;
                pt->v = 1.0f;
                pt++;
                pos.x = p->pos.x - halfSide + context->minusCameraX;
                pos.y = halfSide + p->pos.y + context->minusCameraY;
                pt->x = (pos.x * context->worldToClipX[0]) + (pos.y * context->worldToClipX[1]) + zx;
                pt->y = (pos.x * context->worldToClipY[0]) + (pos.y * context->worldToClipY[1]) + zy;
                pt->z = (pos.x * context->worldToEye[0][2]) + (pos.y * context->worldToEye[1][2]) + zz;
                pt->r = red;
                pt->g = green;
                pt->b = blue;
                pt->u = 1.0f;
                pt->v = 0.0f;
                pt++;
                pos.x = p->pos.x - halfSide + context->minusCameraX;
                pos.y = p->pos.y - halfSide + context->minusCameraY;
                pt->x = (pos.x * context->worldToClipX[0]) + (pos.y * context->worldToClipX[1]) + zx;
                pt->y = (pos.x * context->worldToClipY[0]) + (pos.y * context->worldToClipY[1]) + zy;
                pt->z = (pos.x * context->worldToEye[0][2]) + (pos.y * context->worldToEye[1][2]) + zz;
                pt->r = red;
                pt->g = green;
                pt->b = blue;
                pt->u = 0.0f;
                pt->v = 0.0f;
            }
            renderInfo.simpleSprite = (T3D_OBJECT*)*sprite->currentBMInfo;
            ret = t3dDeferPolygon(context, NULL, 4, &renderInfo, flags);
            if (ret > 0)
                context->polygonCount++;
            else if (ret < 0)
                break;
        } while (index != -1);
        break;
    }
    return 0;
}
