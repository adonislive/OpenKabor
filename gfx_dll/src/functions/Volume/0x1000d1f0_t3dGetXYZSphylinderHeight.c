/* 0x1000d1f0 t3dGetXYZSphylinderHeight: a sphylinder's height. t3dGetActorWorldX has the same code; the linker kept one copy. */
#include "Volume.h"

float __cdecl t3dGetXYZSphylinderHeight(XYZSphylinder* sphylinder)   /* 0x1000d1f0 */
{
    return sphylinder->height;
}
