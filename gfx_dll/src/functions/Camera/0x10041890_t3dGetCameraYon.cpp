/* 0x10041890 t3dGetCameraYon: how far in front of a camera its far plane is. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" float t3dGetCameraYon(T3D_CAMERA* camera)
{
    return camera->yon;
}
