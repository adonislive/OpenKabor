/* 0x10011d60 t3dGetCameraImageBufferWidth: the width of a camera's image buffer.
   t3dGetCompositeSpriteDefinition has the same code; the linker kept one copy. */
#include "T3ddev.h"

extern "C" unsigned int t3dGetCameraImageBufferWidth(T3D_CAMERA* camera)   /* 0x10011d60 */
{
    return camera->imageBufferWidth;
}
