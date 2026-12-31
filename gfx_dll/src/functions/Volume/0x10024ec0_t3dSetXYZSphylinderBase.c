/* 0x10024ec0 t3dSetXYZSphylinderBase: sets a sphylinder's base. Gives 0. t3dSetXYZSphereCenter has the same code; the linker kept one
   copy. */
#include "Volume.h"

int __cdecl t3dSetXYZSphylinderBase(XYZSphylinder* sphylinder, T3D_XYZ* base)   /* 0x10024ec0 */
{
    sphylinder->base = *base;
    return 0;
}
