/* 0x100161b0 t3dDuplicateXYZSphere: a copy of a sphere. t3dDuplicatePlane has the same code; the linker kept one copy. */
#include "Volume.h"

T3D_XYZSPHERE* __cdecl t3dDuplicateXYZSphere(T3D_XYZSPHERE* sphere)   /* 0x100161b0 */
{
    T3D_XYZSPHERE* copy = (T3D_XYZSPHERE*)t3dAllocateMemory(sizeof(T3D_XYZSPHERE));

    if (copy)
        *copy = *sphere;
    return copy;
}
