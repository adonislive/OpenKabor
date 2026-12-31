/* 0x10041870 t3dGetCameraRenderBufferWidth: the width of a camera's render buffer. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" unsigned int t3dGetCameraRenderBufferWidth(T3D_CAMERA* camera)
{
    return camera->renderBufferWidth;
}
