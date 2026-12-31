/* 0x1000d1f0 t3dGetXYZSphereRadius: a sphere's radius. t3dGetActorWorldX has the same code; the linker kept one copy. */
#include "Volume.h"

float __cdecl t3dGetXYZSphereRadius(T3D_XYZSPHERE* sphere)   /* 0x1000d1f0 */
{
    return sphere->radius;
}
