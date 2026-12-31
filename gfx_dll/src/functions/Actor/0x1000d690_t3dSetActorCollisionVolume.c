/* 0x1000d690 t3dSetActorCollisionVolume: gives the actor a copy of the volume in place of the one it had, which is freed. Gives 0, or -49855 for a
   volume of an unknown type; the actor keeps the one it had then. */
#include "Actor.h"

int __cdecl t3dSetActorCollisionVolume(T3D_WORLD* world, T3D_ACTORINSTANCE* actor, Volume* volume)   /* 0x1000d690 */
{
    int result = 0;
    Volume* copy = t3dDuplicateVolume(world, volume);

    if (!copy)
        result = -49855;
    else {
        t3dDestroyVolume(world, actor->collisionVolume);
        actor->collisionVolume = copy;
        if (copy->type == 4)
            ((T3D_SPHERELISTINSTANCE*)copy)->actor = actor;
    }
    return result;
}
