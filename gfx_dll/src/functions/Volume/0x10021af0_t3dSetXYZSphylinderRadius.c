/* 0x10021af0 t3dSetXYZSphylinderRadius: sets a sphylinder's radius. Gives 0. t3dSetSphereListDefinitionBoundingRadius has the same
   code; the linker kept one copy. */
#include "Volume.h"

int __cdecl t3dSetXYZSphylinderRadius(XYZSphylinder* sphylinder, float radius)   /* 0x10021af0 */
{
    sphylinder->radius = radius;
    return 0;
}
