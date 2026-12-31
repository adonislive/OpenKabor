/* 0x10041950 t3dSetCameraLens: sets how a camera sees: its field of view (512 to the circle), the picture's width divided by its height, its
   near and its far plane. Gives 0, -1 without a camera, -2 when the near plane is not before the far one. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" int __cdecl t3dSetCameraLens(T3D_CAMERA* camera, float fieldOfView, float aspect, float nearPlane, float farPlane)
{
    int result = 0;

    if (!camera)
        result = -1;
    else if (nearPlane >= farPlane)
        result = -2;
    else {
        camera->halfViewAngle = fieldOfView * 0.5f;
        camera->aspectRatio = aspect;
        camera->hither = nearPlane;
        camera->yon = farPlane;
        camera->scaleZ = 20000.0f / (20000.0f - nearPlane);
    }
    return result;
}
