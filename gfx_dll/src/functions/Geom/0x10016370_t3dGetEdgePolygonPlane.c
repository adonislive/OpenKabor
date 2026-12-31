/* 0x10016370 t3dGetEdgePolygonPlane: copies the normal of an edge polygon to `normal` and gives its distance: minus the product of the
   normal and a point of the plane. */
#include "Geom.h"

float __cdecl t3dGetEdgePolygonPlane(T3D_EDGEPOLYGON* polygon, T3D_XYZ* normal)   /* 0x10016370 */
{
    *normal = polygon->plane.normal;
    return polygon->plane.distance;
}
