/* 0x10024e20 t3dCreateXYZSphylinder: a new sphylinder with a place of its own. */
#include "Volume.h"

void* __cdecl t3dAllocateMemory(unsigned int size);                                 /* 0x10081140 */

XYZSphylinder* __cdecl t3dCreateXYZSphylinder(T3D_XYZ* base, float height, float radius)   /* 0x10024e20 */
{
    XYZSphylinder* sphylinder;

    sphylinder = (XYZSphylinder*)t3dAllocateMemory(sizeof(XYZSphylinder));
    if (sphylinder) {
        sphylinder->type = 0x2d;
        sphylinder->base = *base;
        sphylinder->height = height;
        sphylinder->radius = radius;
    }
    return sphylinder;
}
