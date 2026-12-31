/* 0x1000afa0 t3dGetCameraHither: how far in front of a camera its near plane is.
   t3dGet3DSpriteDefinitionBoundingRadius has the same code; the linker kept one copy. */
#include "T3ddev.h"

extern "C" float t3dGetCameraHither(T3D_CAMERA* camera)   /* 0x1000afa0 */
{
    return camera->hither;
}
