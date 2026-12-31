/* 0x10024de0 t3dGetSphylinderHeight: a sphylinder's height. t3dGetSphereRadius has the same code; the linker kept one copy. */
#include "Volume.h"

float __cdecl t3dGetSphylinderHeight(Sphylinder* sphylinder)   /* 0x10024de0 */
{
    return sphylinder->height;
}
