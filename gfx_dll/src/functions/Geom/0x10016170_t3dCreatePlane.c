/* 0x10016170 t3dCreatePlane: makes a plane with this normal and distance (Plane in Geom.h: the distance is used with either sign).
   t3dDestroyPlane 0x10024e80 frees it. */
#include "Geom.h"

Plane* __cdecl t3dCreatePlane(T3D_XYZ* normal, float distance)   /* 0x10016170 */
{
    Plane* plane = (Plane*)t3dAllocateMemory(sizeof(Plane));

    if (plane) {
        plane->type = 0x2f;
        plane->normal = *normal;
        plane->distance = distance;
    }
    return plane;
}
