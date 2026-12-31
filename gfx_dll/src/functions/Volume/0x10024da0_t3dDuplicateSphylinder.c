/* 0x10024da0 t3dDuplicateSphylinder: a copy of a sphylinder that belongs to nothing yet. */
#include "Volume.h"

void* __cdecl t3dAllocateMemory(unsigned int size);                                 /* 0x10081140 */

Sphylinder* __cdecl t3dDuplicateSphylinder(Sphylinder* from)   /* 0x10024da0 */
{
    Sphylinder* sphylinder;

    sphylinder = (Sphylinder*)t3dAllocateMemory(sizeof(Sphylinder));
    if (sphylinder) {
        *sphylinder = *from;
        sphylinder->owner = 0;
    }
    return sphylinder;
}
