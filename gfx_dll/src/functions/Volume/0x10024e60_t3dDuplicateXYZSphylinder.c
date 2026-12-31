/* 0x10024e60 t3dDuplicateXYZSphylinder: a copy of a sphylinder. */
#include "Volume.h"

void* __cdecl t3dAllocateMemory(unsigned int size);                                 /* 0x10081140 */

XYZSphylinder* __cdecl t3dDuplicateXYZSphylinder(XYZSphylinder* from)   /* 0x10024e60 */
{
    XYZSphylinder* sphylinder;

    sphylinder = (XYZSphylinder*)t3dAllocateMemory(sizeof(XYZSphylinder));
    if (sphylinder)
        *sphylinder = *from;
    return sphylinder;
}
