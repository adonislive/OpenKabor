/* 0x10024cd0 t3dDuplicateSphere: a copy of a sphere that belongs to nothing yet. */
#include "Volume.h"

void* __cdecl t3dAllocateMemory(unsigned int size);                                 /* 0x10081140 */

Sphere* __cdecl t3dDuplicateSphere(Sphere* from)   /* 0x10024cd0 */
{
    Sphere* sphere;

    sphere = (Sphere*)t3dAllocateMemory(sizeof(Sphere));
    if (sphere) {
        *sphere = *from;
        sphere->owner = 0;
    }
    return sphere;
}
