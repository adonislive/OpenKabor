/* 0x1000d1b0 t3dGetCameraImageBufferHeight: the height of a camera's image buffer.
   t3dGetActorCurrentAction has the same code; the linker kept one copy. */
#include "T3ddev.h"

extern "C" unsigned int t3dGetCameraImageBufferHeight(T3D_CAMERA* camera)   /* 0x1000d1b0 */
{
    return camera->imageBufferHeight;
}
