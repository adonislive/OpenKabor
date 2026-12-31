/* 0x10041860 t3dGetCameraRenderBufferPtr: a camera's render buffer. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" void* t3dGetCameraRenderBufferPtr(T3D_CAMERA* camera)
{
    return camera->renderBuffer;
}
