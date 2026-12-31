// COMPILE_FLAGS: /O2
/* 0x1005ab50 t3dDestroyParticleCloud: frees a particle cloud with its particles and its blit sprite, and takes it out of the world. Its two
   children and its definition have one user less; with flag 0x2000 the definition is freed too when no other cloud uses it. Gives 0, or
   -49851 and does nothing while someone uses the cloud. A free place of the world's list (0 or a small number) is passed over. */
#include "Pcloud.h"

int __cdecl t3dDestroyParticleCloud(T3D_WORLD* world, T3D_PARTICLECLOUDINSTANCE** pcloud)
{
    T3D_PARTICLECLOUDINSTANCE* cloud = *pcloud;
    PCloudDef* definition;
    int result;

    if (cloud == NULL || ((int)cloud > 0 && (int)cloud < 50000))
        return 0;
    if (cloud->shareCount != 0)
        return -49851;
    if (cloud->childInstance != NULL)
        t3dUnshareObject((T3D_OBJECT*)cloud->childInstance);
    if (cloud->childInstance2 != NULL)
        t3dUnshareObject((T3D_OBJECT*)cloud->childInstance2);
    if (cloud->definition != NULL)
        cloud->definition->shareCount--;
    if (cloud->base.spawn.object != NULL)
        t3dBindParticleCloudSpawn(cloud, NULL);
    if (cloud->base.gravity.object != NULL)
        t3dBindParticleCloudGravity(cloud, NULL);
    if (cloud->blitSprite != NULL)
        t3dDestroyBlitSprite(world, cloud->blitSprite);
    if (cloud->flags & 1)
        t3dRemoveEntryFromDictionary(world, cloud->tag);
    result = _t3dRemoveItemFromList(world, cloud);
    if (cloud->tag != NULL)
        t3dFreeMemory(cloud->tag);
    if (cloud->base.flags & 0x2000) {
        definition = cloud->definition;
        if (definition->shareCount == 1) {
            if (definition->blitSpriteDefinition != NULL)
                t3dUnshareObject((T3D_OBJECT*)definition->blitSpriteDefinition);
            if (definition->flags & 1)
                t3dRemoveEntryFromDictionary(world, definition->tag);
            _t3dRemoveItemFromList(world, definition);
            if (definition->tag != NULL)
                t3dFreeMemory(definition->tag);
            t3dFreeMemory(definition);
        }
    }
    t3dFreePCloudInstBase(&cloud->base);
    t3dFreeMemory(cloud);
    return result;
}
