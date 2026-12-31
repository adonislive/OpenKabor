/* 0x100417f0 t3dGetCameraAssociatedActor: the actor a camera goes with, 0: none. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"
extern "C" {
#include "Zoneapi.h"
}

extern "C" T3D_ACTORINSTANCE* t3dGetCameraAssociatedActor(T3D_WORLD* world, T3D_CAMERA* camera)
{
    if (camera->associatedActorNumber < 0)
        return NULL;
    return (T3D_ACTORINSTANCE*)world->actorInstanceList[camera->associatedActorNumber];
}
