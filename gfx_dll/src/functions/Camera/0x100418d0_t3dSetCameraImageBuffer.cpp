/* 0x100418d0 t3dSetCameraImageBuffer: gives a camera its image buffer and the size of it. Gives 0, -1 without a camera. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" int t3dSetCameraImageBuffer(T3D_CAMERA* camera, void* buffer, unsigned int width, unsigned int height)
{
    int result = 0;

    if (!camera)
        result = -1;
    else {
        camera->imageBuffer = buffer;
        camera->imageBufferWidth = width;
        camera->field_40 = width;
        camera->imageBufferHeight = height;
    }
    return result;
}
