/* 0x1002deb0 _t3dParseBinaryPolyhedronDef: fragment type 0x17, a polyhedron's definition: its vertices and its faces with their
   edges. Gives what t3dDefinePolyhedron 0x1001e860 gives: the definition, or 0 when the tag belongs to an object of another type. */
#include "WorldFile.h"
#include "Polyhdrn.h"

typedef struct BinaryPolyhedronDef {
    int tag;
    unsigned int flags;                 /* 0x04: 1: the scale comes first, 2: each polygon has its plane */
    unsigned int numVertices;           /* 0x08 */
    unsigned int numPolygons;           /* 0x0C */
    float radius;                       /* 0x10 */
    int data[1];                        /* 0x14 */
} BinaryPolyhedronDef;

float __cdecl t3dFloatSqrt(float x);   /* 0x1007c220 */
int __cdecl t3dCalculateNormalToEdgePolygon(T3D_EDGEPOLYGON* polygon);   /* 0x10016430 */
PolyhedronDefinition* __cdecl t3dDefinePolyhedron(T3D_WORLD* world, const char* tag, float radius, unsigned int polygonCount,
    T3D_EDGEPOLYGON* polygonList, unsigned int vertexCount, T3D_XYZ* vertexList, float scale);   /* 0x1001e860 */

/* reads a face: its vertices' numbers, and its plane if it is there; 0, or -49858 for more than 100 MB of edges. The name is the PPC client's */
static __inline int _t3dParseBinaryEdgePolygon(int** at, T3D_EDGEPOLYGON* face, T3D_XYZ* vertices, int hasNormals)
{
    unsigned int count;
    int error, first, vertex;
    T3D_EDGE* edge;
    T3D_EDGE* lastEdge;
    T3D_XYZ* from;
    T3D_XYZ* to;
    float dx, dy, dz, x, y, z;
    int* data;

    data = *at;
    error = 0;
    count = *data++;
    face->type = 0x33;
    face->numEdges = count;
    face->edges = (T3D_EDGE*)t3dAllocateMemory(count * sizeof(T3D_EDGE));
    if (!face->edges)
        error = -49858;
    else {
        edge = face->edges;
        lastEdge = edge + count;
        first = *data++;
        vertex = first;
        for (; edge < lastEdge; edge++) {
            edge->type = 0x32;
            from = vertices + vertex;
            edge->vertex1 = from;
            if (edge < lastEdge - 1)
                vertex = *data++;
            else
                vertex = first;
            to = vertices + vertex;
            edge->vertex2 = to;
            dx = from->x - to->x;
            dy = from->y - to->y;
            dz = from->z - to->z;
            edge->length = t3dFloatSqrt(dx * dx + dy * dy + dz * dz);
            if (edge->length != 0.0f)
                edge->inverseLength = 1.0f / edge->length;
            else
                edge->inverseLength = 0.0f;
        }
        if (hasNormals) {
            face->plane.normal = *(T3D_XYZ*)data;
            data += 3;
            face->plane.distance = *(float*)data++;
        } else
            t3dCalculateNormalToEdgePolygon(face);
        x = (float)(face->plane.normal.x < 0.0f ? -(double)face->plane.normal.x : face->plane.normal.x);
        y = (float)(face->plane.normal.y < 0.0f ? -(double)face->plane.normal.y : face->plane.normal.y);
        z = (float)(face->plane.normal.z < 0.0f ? -(double)face->plane.normal.z : face->plane.normal.z);
        if (x >= y && x >= z)
            face->dominantAxis = 2;
        else if (y >= z)
            face->dominantAxis = 3;
        else
            face->dominantAxis = 1;
    }
    *at = data;
    return error;
}

PolyhedronDefinition* __cdecl _t3dParseBinaryPolyhedronDef(T3D_BINARYLOADCONTEXT* file)   /* 0x1002deb0 */
{
    T3D_EDGEPOLYGON* faces;
    BinaryPolyhedronDef* fragment = (BinaryPolyhedronDef*)file->fragment;
    int* data = fragment->data;
    int hasNormals = 0;
    float scale;
    T3D_XYZ* vertices;
    T3D_EDGEPOLYGON* face;
    T3D_EDGEPOLYGON* end;
    PolyhedronDefinition* definition;
    int error;

    if (fragment->flags & 2)
        hasNormals = 1;
    if (fragment->flags & 1)
        scale = *(float*)data++;
    else
        scale = 1.0f;
    vertices = (T3D_XYZ*)data;
    data += fragment->numVertices * 3;
    faces = (T3D_EDGEPOLYGON*)t3dAllocateMemory(fragment->numPolygons * sizeof(T3D_EDGEPOLYGON));
    if (!faces)
        return 0;
    end = faces + fragment->numPolygons;
    for (face = faces; face < end; face++) {
        error = _t3dParseBinaryEdgePolygon(&data, face, vertices, hasNormals);
        if (error) {
            for (face--; face >= faces; face--)
                t3dFreeMemory(face->edges);
            t3dFreeMemory(faces);
            return 0;
        }
    }
    definition = t3dDefinePolyhedron(file->world, getFragmentTag(file, fragment->tag), fragment->radius, fragment->numPolygons, faces,
                                     fragment->numVertices, vertices, scale);
    end = faces + fragment->numPolygons;
    for (face = faces; face < end; face++)
        t3dFreeMemory(face->edges);
    t3dFreeMemory(faces);
    if (definition && file->loadFlags) {
        definition->flags |= 0x10;
        definition->defaultInstance->flags |= 0x10;
    }
    return definition;
}
