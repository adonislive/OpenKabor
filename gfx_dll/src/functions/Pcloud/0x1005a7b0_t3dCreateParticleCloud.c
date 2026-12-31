// COMPILE_FLAGS: /O2
/* 0x1005a7b0 t3dCreateParticleCloud: makes a particle cloud (type 0x4d) of a definition at `place` and puts it in the world's list. child and
   child2 are clouds that its particles go on in after they hit something (0: none). The definition and both children have one user more, the
   cloud itself starts with none. With a blit sprite definition it gets a blit sprite of its own, whose pictures its particles go
   through. Gives the cloud.
   When its particles live less than 4 seconds and it has no gravity and neither flag 0x80 nor flag 1, the definition gets flag 0x40000 (fewer
   particles far from the camera), so only clouds made after this one have it. Unless its spawn type is 0 or 4 it then also gets flag 0x200
   and bounds that reach as far as a particle comes along the spawn normal. The DLL's own mistake: these bounds start at 0, 0, 0 and not at
   the cloud's place, so the cloud can be left out while it is in view. With flag 0x400, which all clouds in the game's files have, that
   doesn't happen: its first particle puts the bounds round itself (t3dUpdateParticle 0x1005ce60). */
#include "Pcloud.h"

T3D_PARTICLECLOUDINSTANCE* __cdecl t3dCreateParticleCloud(T3D_WORLD* world, PCloudDef* definition, T3D_XYZ* place, T3D_PARTICLECLOUDINSTANCE* child,
                                               T3D_PARTICLECLOUDINSTANCE* child2)
{
    T3D_PARTICLECLOUDINSTANCE* cloud;
    T3D_PARTICLECLOUDINSTANCE_BASE* childBase = NULL;
    T3D_PARTICLECLOUDINSTANCE_BASE* child2Base = NULL;
    T3D_PARTICLECLOUDINSTANCE_BASE* base;
    SimpleSprite* sprite;
    float seconds;
    float x;
    float y;
    float z;

    cloud = (T3D_PARTICLECLOUDINSTANCE*)t3dAllocateMemory(sizeof(T3D_PARTICLECLOUDINSTANCE));
    if (cloud != NULL) {
        cloud->type = 0x4d;
        cloud->tag = NULL;
        cloud->flags = 0;
        cloud->shareCount = 0;
        cloud->definition = definition;
        if (child != NULL)
            childBase = &child->base;
        if (child2 != NULL)
            child2Base = &child2->base;
        t3dInitPCloudInstBase(&cloud->base, &definition->base, world->time, g_fPCloudDensityMultiplier, place, childBase, child2Base);
        cloud->base.worldInfo = &cloud->worldInfo;
        if (_t3dAddItemToList(world, cloud)) {
            t3dFreePCloudInstBase(&cloud->base);
            t3dFreeMemory(cloud);
            cloud = NULL;
            goto done;
        }
        t3dShareObject((T3D_OBJECT*)definition);
        cloud->childInstance = child;
        if (child != NULL)
            t3dShareObject((T3D_OBJECT*)child);
        cloud->childInstance2 = child2;
        if (child2 != NULL)
            t3dShareObject((T3D_OBJECT*)child2);
        cloud->blitSprite = NULL;
        if (definition->blitSpriteDefinition != NULL && definition->blitSpriteDefinition->defaultInstance != NULL) {
            cloud->blitSprite = t3dCreateBlitSprite(world, definition->blitSpriteDefinition);
            if (cloud->blitSprite == NULL) {
                t3dUnshareObject((T3D_OBJECT*)definition);
                _t3dRemoveItemFromList(world, cloud);
                t3dFreePCloudInstBase(&cloud->base);
                t3dFreeMemory(cloud);
                cloud = NULL;
                goto done;
            }
            sprite = (SimpleSprite*)cloud->blitSprite->simpleSprite;
            cloud->base.frameCount = sprite->definition->numFrames;
            cloud->base.frameStep = sprite->definition->defaultInstance->updateInterval;
            cloud->base.firstFrame = sprite->definition->defaultInstance->currentFrame;
        }
        base = &cloud->base;
        if (base != NULL && base->lifespan < 4000 && !(base->flags & 0x80) && base->gravityStrength == 0.0f && !(base->flags & 1)) {
            cloud->definition->base.flags |= 0x40000;
            if (cloud->definition->base.spawnType & 3) {
                seconds = (float)base->lifespan * 0.001f;
                base->min.x = 0.0f;
                base->min.y = 0.0f;
                base->min.z = 0.0f;
                x = seconds * base->spawnNormal.x * base->velocityScale;
                base->max.x = x;
                y = seconds * base->spawnNormal.y * base->velocityScale;
                base->max.y = y;
                z = seconds * base->spawnNormal.z * base->velocityScale;
                base->max.z = z;
                if (cloud->definition->blitSpriteDefinition != NULL) {
                    base->max.x = x + cloud->definition->blitSpriteDefinition->defaultInstance->renderInfo.uAxis.x;
                    base->max.y = y + cloud->definition->blitSpriteDefinition->defaultInstance->renderInfo.uAxis.y;
                    base->max.z = z + cloud->definition->blitSpriteDefinition->defaultInstance->renderInfo.uAxis.z;
                }
                base->flags |= 0x200;
            }
        }
    }
done:
    return cloud;
}
