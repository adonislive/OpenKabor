/* 0x100417e0 t3dDestroyCamera: frees a camera. Gives 0. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" void t3dFreeMemory(void* memory);               /* 0x100813a0 */

extern "C" int t3dDestroyCamera(T3D_CAMERA* camera)
{
    t3dFreeMemory(camera);
    return 0;
}
