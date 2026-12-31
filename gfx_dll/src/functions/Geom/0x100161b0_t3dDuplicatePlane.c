/* 0x100161b0 t3dDuplicatePlane: makes a copy of a plane. t3dDestroyPlane 0x10024e80 frees it. */
#include "Geom.h"

Plane* __cdecl t3dDuplicatePlane(Plane* plane)   /* 0x100161b0 */
{
    Plane* copy = (Plane*)t3dAllocateMemory(sizeof(Plane));

    if (copy)
        *copy = *plane;
    return copy;
}
