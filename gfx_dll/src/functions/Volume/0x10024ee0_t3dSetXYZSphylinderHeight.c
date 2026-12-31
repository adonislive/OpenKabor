/* 0x10024ee0 t3dSetXYZSphylinderHeight: sets a sphylinder's height. Gives 0. t3dSetXYZSphereRadius has the same code; the linker kept one
   copy. */
#include "Volume.h"

int __cdecl t3dSetXYZSphylinderHeight(XYZSphylinder* sphylinder, float height)   /* 0x10024ee0 */
{
    sphylinder->height = height;
    return 0;
}
