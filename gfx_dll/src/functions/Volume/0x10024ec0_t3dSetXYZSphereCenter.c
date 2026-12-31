/* 0x10024ec0 t3dSetXYZSphereCenter: sets a sphere's center. Gives 0. t3dSetXYZSphylinderBase has the same code; the linker kept one
   copy. */
#include "Volume.h"

int __cdecl t3dSetXYZSphereCenter(T3D_XYZSPHERE* sphere, T3D_XYZ* center)   /* 0x10024ec0 */
{
    sphere->center = *center;
    return 0;
}
