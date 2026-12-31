/* 0x10041930 s3dSetCameraActorYon: how far in front of a camera the far plane for actors is; 0: actors have none of their own.
   Gives 0, -1 without a camera. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" int s3dSetCameraActorYon(T3D_CAMERA* camera, float yon)
{
    int result = 0;

    if (!camera)
        result = -1;
    else
        camera->actorYon = yon;
    return result;
}
