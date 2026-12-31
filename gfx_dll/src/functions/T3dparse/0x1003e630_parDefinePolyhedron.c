/* 0x1003e630 parDefinePolyhedron: defines a polyhedron with what the parser has read; returns 1 when something else has the tag. Named as
   in the PPC client, definePolyhedronWithErrorHandling here before. */
#include "T3dparse.h"
#include "Polyhdrn.h"

PolyhedronDefinition* __cdecl t3dDefinePolyhedron(T3D_WORLD* world, const char* tag, float radius, unsigned int polygonCount,
    T3D_EDGEPOLYGON* polygonList, unsigned int vertexCount, T3D_XYZ* vertexList, float scale);   /* 0x1001e860 */

int __cdecl parDefinePolyhedron(T3D_PARSECONTEXT* parser, const char* tag, float radius, float scale, unsigned int vertexCount,
    T3D_XYZ* vertexList, unsigned int polygonCount, T3D_EDGEPOLYGON* polygonList)   /* 0x1003e630 */
{
    T3D_WORLD* world = parser->world;

    if (!t3dDefinePolyhedron(world, tag, radius, polygonCount, polygonList, vertexCount, vertexList, scale)) {
        _t3dParseError(parser, "cannot define polyhedron: %s", tag);
        return 1;
    }
    return 0;
}
