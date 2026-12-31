/* 0x100161d0 t3dGetPlaneEquation: copies the normal of a plane to `normal` and gives its distance. */
#include "Geom.h"

float __cdecl t3dGetPlaneEquation(Plane* plane, T3D_XYZ* normal)   /* 0x100161d0 */
{
    *normal = plane->normal;
    return plane->distance;
}
