/* 0x10024ea0 t3dGetXYZSphereCenter: copies a sphere's center. Gives 0. t3dGetVertexPosition has the same code; the linker kept one
   copy. */
#include "Volume.h"

int __cdecl t3dGetXYZSphereCenter(T3D_XYZSPHERE* sphere, T3D_XYZ* center)   /* 0x10024ea0 */
{
    *center = sphere->center;
    return 0;
}
