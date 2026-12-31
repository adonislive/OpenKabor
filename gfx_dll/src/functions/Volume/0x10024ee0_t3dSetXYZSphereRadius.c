/* 0x10024ee0 t3dSetXYZSphereRadius: sets a sphere's radius. Gives 0. t3dSetXYZSphylinderHeight has the same code; the linker kept one
   copy. */
#include "Volume.h"

int __cdecl t3dSetXYZSphereRadius(T3D_XYZSPHERE* sphere, float radius)   /* 0x10024ee0 */
{
    sphere->radius = radius;
    return 0;
}
