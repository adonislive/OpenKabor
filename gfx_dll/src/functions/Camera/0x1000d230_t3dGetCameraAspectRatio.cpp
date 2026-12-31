/* 0x1000d230 t3dGetCameraAspectRatio: the width of a camera's view divided by its height.
   t3dGetActorRoll has the same code; the linker kept one copy. */
#include "T3ddev.h"

extern "C" float t3dGetCameraAspectRatio(T3D_CAMERA* camera)   /* 0x1000d230 */
{
    return camera->aspectRatio;
}
