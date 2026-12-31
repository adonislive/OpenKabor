/* 0x10024d70 t3dCreateSphylinder: a new sphylinder without a place of its own. */
#include "Volume.h"

void* __cdecl t3dAllocateMemory(unsigned int size);                                 /* 0x10081140 */

Sphylinder* __cdecl t3dCreateSphylinder(float height, float radius)   /* 0x10024d70 */
{
    Sphylinder* sphylinder;

    sphylinder = (Sphylinder*)t3dAllocateMemory(sizeof(Sphylinder));
    if (sphylinder) {
        sphylinder->type = 0x2c;
        sphylinder->owner = 0;
        sphylinder->height = height;
        sphylinder->radius = radius;
    }
    return sphylinder;
}
