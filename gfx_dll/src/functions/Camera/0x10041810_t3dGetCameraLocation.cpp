/* 0x10041810 t3dGetCameraLocation: where a camera is, which region of the world that is in, and which way it looks. Gives 0. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"
extern "C" {
#include "Zoneapi.h"
}

extern "C" int t3dGetCameraLocation(T3D_CAMERA* camera, T3D_LOCATION* location)
{
    location->regionNumber = camera->regionNumber;
    location->position = camera->position;
    location->heading = camera->heading;
    location->pitch = camera->pitch;
    location->roll = camera->roll;
    return 0;
}
