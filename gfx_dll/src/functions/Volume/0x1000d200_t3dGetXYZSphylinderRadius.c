/* 0x1000d200 t3dGetXYZSphylinderRadius: a sphylinder's radius. t3dGetActorWorldY has the same code; the linker kept one copy. */
#include "Volume.h"

float __cdecl t3dGetXYZSphylinderRadius(XYZSphylinder* sphylinder)   /* 0x1000d200 */
{
    return sphylinder->radius;
}
