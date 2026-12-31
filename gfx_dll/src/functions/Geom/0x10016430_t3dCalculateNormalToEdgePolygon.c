/* 0x10016430 t3dCalculateNormalToEdgePolygon: works out the plane of an edge polygon from the vertices v0, v1, v2 that its first three
   edges begin at: the normal is the vector product (v0 - v1) x (v2 - v1) at length 1, the distance minus the product of the normal and
   v1. When the product is exactly 0, the normal is 0, 0, 0: the three are on one line, and rounding has left no rest. Gives 1, or -1
   with fewer than two edges; but with exactly two it reads a third one that is not there: the DLL's own mistake.
   Two things the bytes need, the same in t3dCalculateNormalToPolygon: the normal stored through its own pointer (stored straight
   into the polygon, two of its parts go before the distance), and the parentheses exactly as here: VC6 keeps them, and they move
   the end of the block's first scheduling stretch, so other placements order the last stores differently. */
#include "Geom.h"

int __cdecl t3dCalculateNormalToEdgePolygon(T3D_EDGEPOLYGON* polygon)   /* 0x10016430 */
{
    int result = 1;
    T3D_XYZ* v1;
    float x;
    float y;
    float z;
    T3D_XYZ* v0;
    T3D_XYZ* v2;
    float nx;
    float ny;
    float nz;
    float scale;
    T3D_XYZ* normal;
    float ux, uy, uz, vx, vy, vz;

    if (polygon->numEdges < 2)
        result = -1;
    else {
        v1 = polygon->edges[1].vertex1;
        x = v1->x;
        y = v1->y;
        z = v1->z;
        v0 = polygon->edges[0].vertex1;
        v2 = polygon->edges[2].vertex1;
        ux = v0->x - x;
        uy = v0->y - y;
        uz = v0->z - z;
        vx = v2->x - x;
        vy = v2->y - y;
        vz = v2->z - z;
        nx = (vz * uy) - (vy * uz);
        ny = vx * uz - vz * ux;
        nz = vy * ux - vx * uy;
        scale = t3dFloatInvSqrt_C(nx * nx + (ny * ny + nz * nz));
        nx *= scale;
        ny *= scale;
        nz *= scale;
        polygon->plane.distance = -(nx * x + ny * y + nz * z);
        normal = &polygon->plane.normal;
        normal->x = nx;
        normal->y = ny;
        normal->z = nz;
    }
    return result;
}
