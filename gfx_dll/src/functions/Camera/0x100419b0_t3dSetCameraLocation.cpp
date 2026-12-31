/* 0x100419b0 t3dSetCameraLocation: sets where a camera is and which way it looks. Gives 0, -1 without a camera, -2 without a location,
   -3 for a place in no region of the world. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"
extern "C" {
#include "Zoneapi.h"
}

extern "C" unsigned int t3dGetRegionNumberFromWorldAndXYZ(T3D_WORLD* world, T3D_XYZ* location);   /* 0x1001f320 */

extern "C" int t3dSetCameraLocation(T3D_WORLD* world, T3D_CAMERA* camera, T3D_LOCATION* location)
{
    int result = 0;
    int region;

    if (!camera)
        result = -1;
    else if (!location)
        result = -2;
    else {
        region = t3dGetRegionNumberFromWorldAndXYZ(world, &location->position);
        if (region == -1)
            result = -3;
        else {
            camera->regionNumber = region;
            camera->position = location->position;
            camera->heading = location->heading;
            camera->pitch = location->pitch;
            camera->roll = location->roll;
        }
    }
    return result;
}
