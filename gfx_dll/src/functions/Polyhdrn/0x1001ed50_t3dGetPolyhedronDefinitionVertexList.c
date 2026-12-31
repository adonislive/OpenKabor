/* 0x1001ed50 t3dGetPolyhedronDefinitionVertexList: copies all vertices to vertices, which needs room for
   t3dGetPolyhedronDefinitionNumVertices 0x10014aa0 of them. Gives 0. Neither the DLL nor eqgame calls it. */
#include "Polyhdrn.h"

#include <string.h>

int __cdecl t3dGetPolyhedronDefinitionVertexList(PolyhedronDefinition* definition, T3D_XYZ* vertices)   /* 0x1001ed50 */
{
    memcpy(vertices, definition->vertices, definition->numVertices * sizeof(T3D_XYZ));
    return 0;
}
