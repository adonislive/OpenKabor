// COMPILE_FLAGS: /O2
/* 0x10004230 s3dPointInEdgePolygon: 1 if the point lies inside the polygon, seen in the plane its dominantAxis names (the normal's
   largest part dropped; 2: x, 3: y, else z): each edge, from the polygon's last vertex on, must have the point on its inner side, which side that is
   given by the sign of the normal's dropped part. s3dCollideMovingSphereWithEdgePolygon 0x10003a20 asks it about a polyhedron's polygons. */
#include "Polyhdrn.h"

int __cdecl s3dPointInEdgePolygon(T3D_XYZ* point, T3D_EDGEPOLYGON* polygon)
{
    T3D_EDGE* edge = polygon->edges;
    T3D_EDGE* end = edge + polygon->numEdges;
    T3D_XYZ* current = end[-1].vertex1;
    T3D_XYZ* previous;

    if (polygon->dominantAxis == 2) {
        if (polygon->plane.normal.x > 0.0f) {
            for (; edge < end; edge++) {
                previous = current;
                current = edge->vertex1;
                if ((current->z - previous->z) * (point->y - previous->y)
                        - (current->y - previous->y) * (point->z - previous->z) < 0.0f)
                    return 0;
            }
        } else {
            for (; edge < end; edge++) {
                previous = current;
                current = edge->vertex1;
                if ((previous->z - current->z) * (point->y - previous->y)
                        - (previous->y - current->y) * (point->z - previous->z) < 0.0f)
                    return 0;
            }
        }
    } else if (polygon->dominantAxis == 3) {
        if (polygon->plane.normal.y > 0.0f) {
            for (; edge < end; edge++) {
                previous = current;
                current = edge->vertex1;
                if ((point->z - previous->z) * (current->x - previous->x)
                        - (current->z - previous->z) * (point->x - previous->x) < 0.0f)
                    return 0;
            }
        } else {
            for (; edge < end; edge++) {
                previous = current;
                current = edge->vertex1;
                if ((point->z - previous->z) * (previous->x - current->x)
                        - (previous->z - current->z) * (point->x - previous->x) < 0.0f)
                    return 0;
            }
        }
    } else {
        if (polygon->plane.normal.z > 0.0f) {
            for (; edge < end; edge++) {
                previous = current;
                current = edge->vertex1;
                if ((current->y - previous->y) * (point->x - previous->x)
                        - (point->y - previous->y) * (current->x - previous->x) < 0.0f)
                    return 0;
            }
        } else {
            for (; edge < end; edge++) {
                previous = current;
                current = edge->vertex1;
                if ((previous->y - current->y) * (point->x - previous->x)
                        - (point->y - previous->y) * (previous->x - current->x) < 0.0f)
                    return 0;
            }
        }
    }
    return 1;
}
