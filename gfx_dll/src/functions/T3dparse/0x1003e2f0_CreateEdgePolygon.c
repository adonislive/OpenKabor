/* 0x1003e2f0 CreateEdgePolygon: a polygon of a polyhedron with its edges, from the numbers of its vertices; its plane is the one given,
   or worked out when all four numbers of that are 0. Returns 1 for a vertex number that is too high and, when it has to work out the
   plane, for fewer than two vertices. Its own messages give the name.
   dominantAxis is 2 for x, 3 for y and 1 for z. A vertex number below 0 is not refused: the DLL's own mistake.
   An edge's inverseLength stays 0, although s3dCollideMovingSphereWithEdge 0x10003e00 multiplies by it: the DLL's own mistake. It takes a
   world file in text form to get here; the game's own are all binary.
   x is written unlike y and z because the bytes need it: with the cast it takes its sign change on the FPU stack and goes to memory. */
#include "T3dparse.h"
#include "Polyhdrn.h"

float __cdecl t3dFloatSqrt(float x);                                    /* 0x1007c220 */
int __cdecl _t3dIsValidPlanarEquation(const T3D_PLANAREQUATION* plane);       /* 0x1003ea20 */
int __cdecl t3dCalculateNormalToEdgePolygon(T3D_EDGEPOLYGON* polygon);         /* 0x10016430 */

int __cdecl CreateEdgePolygon(T3D_PARSECONTEXT* parser, T3D_EDGEPOLYGON* polygon, List* numberList, List* vertexList,
                              const T3D_PLANAREQUATION* plane)   /* 0x1003e2f0 */
{
    int count = numberList->length;
    int* numbers = (int*)numberList->items;
    int vertexCount = vertexList->length;
    T3D_XYZ* vertices = (T3D_XYZ*)vertexList->items;
    int i, next;
    T3D_EDGE* edge;
    float dx, dy, dz, x, y, z;

    polygon->type = 0x33;
    polygon->numEdges = count;
    polygon->edges = (T3D_EDGE*)t3dAllocateMemory(count * sizeof(T3D_EDGE));
    for (i = 0; i < count; i++) {
        next = i + 1;
        if (next >= count)
            next = 0;
        if (numbers[i] >= vertexCount) {
            _t3dParseError(parser, "CreateEdgePolygon: index out of range");
            return 1;
        }
        if (numbers[next] >= vertexCount) {
            _t3dParseError(parser, "CreateEdgePolygon: index out of range");
            return 1;
        }
        edge = &polygon->edges[i];
        edge->type = 0x32;
        edge->vertex1 = &vertices[numbers[i]];
        edge->vertex2 = &vertices[numbers[next]];
        dx = edge->vertex1->x - edge->vertex2->x;
        dy = edge->vertex1->y - edge->vertex2->y;
        dz = edge->vertex1->z - edge->vertex2->z;
        edge->length = t3dFloatSqrt(dx * dx + dy * dy + dz * dz);
    }
    if (_t3dIsValidPlanarEquation(plane)) {
        polygon->plane = *plane;
    } else if (t3dCalculateNormalToEdgePolygon(polygon) < 0) {
        _t3dParseError(parser, "CreateEdgePolygon: could not calculate normal");
        return 1;
    }
    x = polygon->plane.normal.x < 0.0f ? -(double)polygon->plane.normal.x : polygon->plane.normal.x;
    y = polygon->plane.normal.y < 0.0f ? -polygon->plane.normal.y : polygon->plane.normal.y;
    z = polygon->plane.normal.z < 0.0f ? -polygon->plane.normal.z : polygon->plane.normal.z;
    if (x >= y && x >= z)
        polygon->dominantAxis = 2;
    else if (y >= x && y >= z)
        polygon->dominantAxis = 3;
    else
        polygon->dominantAxis = 1;
    return 0;
}
