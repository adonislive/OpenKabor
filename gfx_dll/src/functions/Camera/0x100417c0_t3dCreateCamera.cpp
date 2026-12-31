/* 0x100417c0 t3dCreateCamera: a new camera. Only its type is set, all the rest is 0. The DLL's own mistake: so is associatedActorNumber,
   which should be -1, for no actor. Until t3dSetCameraAssociatedActor 0x100418a0 is called, the camera goes with the world's first actor:
   t3dRenderPartialScene 0x1005fa20 leaves that one out of the picture, and crashes if there is none. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" void* t3dAllocateMemory(unsigned int size);      /* 0x10081140 */

extern "C" T3D_CAMERA* t3dCreateCamera()
{
    T3D_CAMERA* camera = (T3D_CAMERA*)t3dAllocateMemory(sizeof(T3D_CAMERA));

    camera->type = 0x39;
    camera->actorYon = 0.0f;
    return camera;
}
