/* 0x100163f0 t3dGetPolygonPlane: makes `plane` a plane (type 0x2f) with the normal and the distance of a polygon: minus the product of
   the normal and a point of the plane. Gives 0. */
#include "Geom.h"

int __cdecl t3dGetPolygonPlane(T3D_POLYGON* polygon, Plane* plane)   /* 0x100163f0 */
{
    plane->type = 0x2f;
    plane->normal = polygon->plane.normal;
    plane->distance = polygon->plane.distance;
    return 0;
}
