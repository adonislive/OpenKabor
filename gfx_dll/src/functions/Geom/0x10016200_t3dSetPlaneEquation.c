/* 0x10016200 t3dSetPlaneEquation: sets the normal and the distance of a plane. Gives 0. */
#include "Geom.h"

int __cdecl t3dSetPlaneEquation(Plane* plane, T3D_XYZ* normal, float distance)   /* 0x10016200 */
{
    plane->normal = *normal;
    plane->distance = distance;
    return 0;
}
