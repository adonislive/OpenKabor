// COMPILE_FLAGS: /O2
/* 0x1005aac0 t3dBindParticleCloudGravity: as t3dBindParticleCloudSpawn 0x1005aa40, for the point that the gravity goes toward. Without flag 0x800
   the gravity has no such point, and nothing happens. Gives 0, or -49858 when there is no memory for more room in the object's reference set.
   The DLL's own mistake: an actor is written into the field for the spawn place. The new particles then start at the actor, and
   the gravity's point stays where it is. A part of a hierarchical sprite goes into the right field. */
#include "Pcloud.h"

int __cdecl t3dBindParticleCloudGravity(T3D_PARTICLECLOUDINSTANCE* cloud, T3D_OBJECT* object)
{
    int result = 0;

    if (cloud->base.flags & 0x800) {
        if (cloud->base.gravity.object != NULL) {
            switch (cloud->base.gravity.object->type) {
            case 0x18:
                t3dRemoveObjectFromActorRefSet((T3D_ACTORINSTANCE*)cloud->base.gravity.object, cloud);
                break;
            case 0x3b:
                t3dRemoveObjectFromHSpriteRefSet(((PCloudDag*)cloud->base.gravity.object)->hierarchicalSprite, cloud);
                break;
            }
        }
        if (object != NULL) {
            switch (object->type) {
            case 0x18:
                cloud->base.spawn.object = object;          /* so in the DLL: the spawn's object, not the gravity's */
                if (t3dAddObjectToActorRefSet((T3D_ACTORINSTANCE*)object, cloud))
                    result = -49858;
                break;
            case 0x3b:
                cloud->base.gravity.object = object;
                if (t3dAddObjectToHSpriteRefSet(((PCloudDag*)object)->hierarchicalSprite, cloud))
                    result = -49858;
                break;
            }
        }
    }
    return result;
}
