/* 0x10041a30 t3dSetCameraToAssociatedActorLocation: puts a camera where the actor is that it goes with. Gives 0, -1 without a camera,
   -2 when it goes with no actor. Unlike t3dSetCameraLocation 0x100419b0 it takes a place in no region too: regionNumber is -1 then. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"
extern "C" {
#include "Zoneapi.h"
}

extern "C" unsigned int t3dGetRegionNumberFromWorldAndXYZ(T3D_WORLD* world, T3D_XYZ* location);   /* 0x1001f320 */

extern "C" int t3dSetCameraToAssociatedActorLocation(T3D_WORLD* world, T3D_CAMERA* camera)
{
    int result = 0;
    T3D_LOCATION* location;

    if (!camera)
        result = -1;
    else if (camera->associatedActorNumber < 0)
        result = -2;
    else {
        location = &((T3D_ACTORINSTANCE*)world->actorInstanceList[camera->associatedActorNumber])->location;
        camera->regionNumber = t3dGetRegionNumberFromWorldAndXYZ(world, &location->position);
        camera->position = location->position;
        camera->heading = location->heading;
        camera->pitch = location->pitch;
        camera->roll = location->roll;
    }
    return result;
}
