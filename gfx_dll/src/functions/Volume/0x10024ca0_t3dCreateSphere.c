/* 0x10024ca0 t3dCreateSphere: a new sphere without a place of its own. */
#include "Volume.h"

void* __cdecl t3dAllocateMemory(unsigned int size);                                 /* 0x10081140 */

Sphere* __cdecl t3dCreateSphere(float radius)   /* 0x10024ca0 */
{
    Sphere* sphere;

    sphere = (Sphere*)t3dAllocateMemory(sizeof(Sphere));
    if (sphere) {
        sphere->type = 0x2a;
        sphere->owner = 0;
        sphere->radius = radius;
    }
    return sphere;
}
