/* 0x10016270 t3dGetSphylinderRadius: a sphylinder's radius. t3dGetEdgeLength has the same code; the linker kept one copy. */
#include "Volume.h"

float __cdecl t3dGetSphylinderRadius(Sphylinder* sphylinder)   /* 0x10016270 */
{
    return sphylinder->radius;
}
