/* 0x10041900 t3dSetCameraRenderBuffer: gives a camera its render buffer and the size of it. Gives 0, -1 without a camera. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" int t3dSetCameraRenderBuffer(T3D_CAMERA* camera, void* buffer, unsigned int width, unsigned int height)
{
    int result = 0;

    if (!camera)
        result = -1;
    else {
        camera->renderBuffer = buffer;
        camera->renderBufferWidth = width;
        camera->renderBufferHeight = height;
    }
    return result;
}
