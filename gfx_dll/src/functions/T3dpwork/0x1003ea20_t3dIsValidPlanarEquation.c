/* 0x1003ea20 _t3dIsValidPlanarEquation: whether a plane is one at all: 0 when all four numbers of it are 0, else 1. */
#include "Geom.h"

int __cdecl _t3dIsValidPlanarEquation(const T3D_PLANAREQUATION* plane)   /* 0x1003ea20 */
{
    if (plane->normal.x == 0.0f && plane->normal.y == 0.0f && plane->normal.z == 0.0f && plane->distance == 0.0f)
        return 0;
    return 1;
}
