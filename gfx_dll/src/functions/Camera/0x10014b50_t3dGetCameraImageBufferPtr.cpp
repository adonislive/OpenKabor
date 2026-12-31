/* 0x10014b50 t3dGetCameraImageBufferPtr: a camera's image buffer. s3dGetDMSpriteDefinition has the same code; the linker kept one copy. */
#include "T3ddev.h"

extern "C" void* t3dGetCameraImageBufferPtr(T3D_CAMERA* camera)   /* 0x10014b50 */
{
    return camera->imageBuffer;
}
