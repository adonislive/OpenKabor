/* 0x10016550 t3dCalculateNormalToPolygon: works out the plane of a polygon from its first three vertices, as
   t3dCalculateNormalToEdgePolygon 0x10016430 does. Gives 1, or -1 with fewer than three vertices.
   The normal's pointer and the parentheses are needed as in t3dCalculateNormalToEdgePolygon. */
#include "Geom.h"

int __cdecl t3dCalculateNormalToPolygon(T3D_POLYGON* polygon)   /* 0x10016550 */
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

    if (polygon->numVertices < 3)
        result = -1;
    else {
        v1 = &polygon->vertexList[polygon->vertexIndexList[1]];
        x = v1->x;
        y = v1->y;
        z = v1->z;
        v0 = &polygon->vertexList[polygon->vertexIndexList[0]];
        v2 = &polygon->vertexList[polygon->vertexIndexList[2]];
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
