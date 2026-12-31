// COMPILE_FLAGS: /O2
/* 0x10003a20 s3dCollideMovingSphereWithEdgePolygon: tests the moving sphere against one polygon of a polyhedron. Only a polygon it moves
   toward, whose plane its center is in front of at the start and nearer to than its radius (or behind) at the end, can be hit: where it
   meets the plane, moved back by its radius onto the polygon, is tested with s3dPointInEdgePolygon 0x10004230; a hit nearer than the
   nearest so far keeps the polygon's normal and how far along it is. A miss, or a sphere that moves along the plane, tests the polygon's
   edges in turn with s3dCollideMovingSphereWithEdge 0x10003e00. 1 if anything was hit. The names are the Mac client's. The bytes need: the
   distance read through a pointer to the polygon's plane; one part of the direction through its own pointer `dir`; copies of the start's x
   and z; the brackets in toEnd; every exit through `result`, set to 0 again on the exit that keeps an earlier hit about as near and
   more head-on; the edge loop written twice. */
#include "Polyhdrn.h"
#include "s3dcoll.h"

int __cdecl s3dPointInEdgePolygon(T3D_XYZ* point, T3D_EDGEPOLYGON* polygon);                    /* 0x10004230 */
int __cdecl s3dCollideMovingSphereWithEdge(S3D_COLLSPHERE_INFO* sphere, T3D_EDGE* from, T3D_EDGE* to);   /* 0x10003e00 */

int __cdecl s3dCollideMovingSphereWithEdgePolygon(S3D_COLLSPHERE_INFO* sphere, T3D_EDGEPOLYGON* polygon)   /* 0x10003a20 */
{
    T3D_PLANAREQUATION* plane = &polygon->plane;
    T3D_XYZ* dir = &sphere->direction;
    int result = 0;
    float facing, toStart, toEnd, fraction, margin;
    float sx, sz;
    T3D_XYZ point;
    T3D_EDGE* edge;
    T3D_EDGE* end;
    T3D_EDGE* previous;

    facing = plane->normal.x * sphere->direction.x + plane->normal.y * sphere->direction.y
        + plane->normal.z * dir->z;
    if (facing < 0.0f) {
        sx = sphere->start.x;
        sz = sphere->start.z;
        toStart = sx * plane->normal.x + sphere->start.y * plane->normal.y + sz * plane->normal.z
            + plane->distance;
        if (toStart > 0.0f) {
            toStart -= sphere->radius;
            toEnd = sphere->end.x * plane->normal.x
                + (sphere->end.y * plane->normal.y + sphere->end.z * plane->normal.z)
                + plane->distance - sphere->radius;
            if (toEnd < 0.0f) {
                if (toStart != toEnd) {
                    fraction = toStart / (toStart - toEnd);
                    margin = sphere->invLength * 0.0001f;
                    if (fraction <= margin + sphere->hitFraction) {
                        if (fraction >= 0.0f) {
                            point.x = fraction * sphere->delta.x + sphere->start.x
                                - plane->normal.x * sphere->radius;
                            point.y = fraction * sphere->delta.y + sphere->start.y
                                - plane->normal.y * sphere->radius;
                            point.z = fraction * sphere->delta.z + sphere->start.z
                                - plane->normal.z * sphere->radius;
                        } else {
                            toStart += sphere->radius;
                            fraction = 0.0f;
                            point.x = sphere->start.x - toStart * plane->normal.x;
                            point.y = sphere->start.y - toStart * plane->normal.y;
                            point.z = sphere->start.z - toStart * plane->normal.z;
                        }
                        if (fraction >= sphere->hitFraction - margin
                            && sphere->hitNormal.x * sphere->direction.x + sphere->hitNormal.y * sphere->direction.y
                                + sphere->hitNormal.z * sphere->direction.z < facing) {
                            result = 0;
                        } else if (s3dPointInEdgePolygon(&point, polygon)) {
                            sphere->hitNormal = plane->normal;
                            sphere->hitFraction = fraction;
                            result = 1;
                        } else {
                            edge = polygon->edges;
                            end = edge + polygon->numEdges;
                            for (previous = end - 1; edge < end; previous = edge, edge++)
                                if (s3dCollideMovingSphereWithEdge(sphere, previous, edge))
                                    result = 1;
                        }
                    }
                } else {
                    edge = polygon->edges;
                    end = edge + polygon->numEdges;
                    for (previous = end - 1; edge < end; previous = edge, edge++)
                        if (s3dCollideMovingSphereWithEdge(sphere, previous, edge))
                            result = 1;
                }
            }
        }
    }
    return result;
}
