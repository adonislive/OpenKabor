/* 0x10024d30 t3dCreateXYZSphere: a new sphere with a place of its own. */
#include "Volume.h"

void* __cdecl t3dAllocateMemory(unsigned int size);                                 /* 0x10081140 */

T3D_XYZSPHERE* __cdecl t3dCreateXYZSphere(T3D_XYZ* center, float radius)   /* 0x10024d30 */
{
    T3D_XYZSPHERE* sphere;

    sphere = (T3D_XYZSPHERE*)t3dAllocateMemory(sizeof(T3D_XYZSPHERE));
    if (sphere) {
        sphere->type = 0x2b;
        sphere->center = *center;
        sphere->radius = radius;
    }
    return sphere;
}
