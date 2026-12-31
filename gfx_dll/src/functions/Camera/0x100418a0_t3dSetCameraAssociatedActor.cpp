/* 0x100418a0 t3dSetCameraAssociatedActor: sets the actor a camera goes with, 0: none. Gives 0. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"
extern "C" {
#include "Zoneapi.h"
}

extern "C" int t3dSetCameraAssociatedActor(T3D_CAMERA* camera, T3D_ACTORINSTANCE* actor)
{
    if (!actor) {
        camera->associatedActorNumber = -1;
        return 0;
    }
    camera->associatedActorNumber = actor->number;
    return 0;
}
