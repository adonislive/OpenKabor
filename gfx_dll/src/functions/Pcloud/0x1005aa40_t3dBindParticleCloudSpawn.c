// COMPILE_FLAGS: /O2
/* 0x1005aa40 t3dBindParticleCloudSpawn: lets the place where a cloud makes its particles follow an object: an actor (type 0x18) or a part of a
   hierarchical sprite (type 0x3b). The cloud leaves the reference set of the object it followed before and joins that of the new one,
   so it is destroyed together with it. Gives 0, or -49858 when there is no memory for more room in the set (from its sixth object on).
   With object 0 it only leaves the set: its place still follows the old object. In the DLL only t3dDestroyParticleCloud 0x1005ab50 does so. */
#include "Pcloud.h"

int __cdecl t3dBindParticleCloudSpawn(T3D_PARTICLECLOUDINSTANCE* cloud, T3D_OBJECT* object)
{
    int result = 0;

    if (cloud->base.spawn.object != NULL) {
        switch (cloud->base.spawn.object->type) {
        case 0x18:
            t3dRemoveObjectFromActorRefSet((T3D_ACTORINSTANCE*)cloud->base.spawn.object, cloud);
            break;
        case 0x3b:
            t3dRemoveObjectFromHSpriteRefSet(((PCloudDag*)cloud->base.spawn.object)->hierarchicalSprite, cloud);
            break;
        }
    }
    if (object != NULL) {
        switch (object->type) {
        case 0x18:
            cloud->base.spawn.object = object;
            if (t3dAddObjectToActorRefSet((T3D_ACTORINSTANCE*)object, cloud))
                result = -49858;
            break;
        case 0x3b:
            cloud->base.spawn.object = object;
            if (t3dAddObjectToHSpriteRefSet(((PCloudDag*)object)->hierarchicalSprite, cloud))
                result = -49858;
            break;
        }
    }
    return result;
}
