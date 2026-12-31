/* 0x10024de0 t3dGetSphereRadius: a sphere's radius. t3dGetSphylinderHeight has the same code; the linker kept one copy. */
#include "Volume.h"

float __cdecl t3dGetSphereRadius(Sphere* sphere)   /* 0x10024de0 */
{
    return sphere->radius;
}
