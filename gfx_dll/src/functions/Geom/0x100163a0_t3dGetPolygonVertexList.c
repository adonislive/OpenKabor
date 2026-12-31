/* 0x100163a0 t3dGetPolygonVertexList: copies the vertices of a polygon, in their order, to `list`, which must have room for all of them
   (t3dGetPolygonNumVertices 0x100162c0). Gives 0. */
#include "Geom.h"

int __cdecl t3dGetPolygonVertexList(T3D_POLYGON* polygon, T3D_XYZ* list)   /* 0x100163a0 */
{
    T3D_XYZ* vertices = polygon->vertexList;
    unsigned int* number = polygon->vertexIndexList;
    unsigned int* end = number + polygon->numVertices;

    for (; number < end; number++)
        *list++ = vertices[*number];
    return 0;
}
