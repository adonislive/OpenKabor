/* 0x10041880 t3dGetCameraViewAngle: the whole field of view, 512 to the circle (the camera keeps half of it). */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" float t3dGetCameraViewAngle(T3D_CAMERA* camera)
{
    return camera->halfViewAngle * 2.0f;
}
