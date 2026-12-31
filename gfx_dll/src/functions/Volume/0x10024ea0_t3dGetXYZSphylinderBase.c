/* 0x10024ea0 t3dGetXYZSphylinderBase: copies a sphylinder's base. Gives 0. t3dGetVertexPosition has the same code; the linker kept one
   copy. */
#include "Volume.h"

int __cdecl t3dGetXYZSphylinderBase(XYZSphylinder* sphylinder, T3D_XYZ* base)   /* 0x10024ea0 */
{
    *base = sphylinder->base;
    return 0;
}
