/* 0x10041850 t3dGetCameraRenderBufferHeight: the height of a camera's render buffer. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" unsigned int t3dGetCameraRenderBufferHeight(T3D_CAMERA* camera)
{
    return camera->renderBufferHeight;
}
