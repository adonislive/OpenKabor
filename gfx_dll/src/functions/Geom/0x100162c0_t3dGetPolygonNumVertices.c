/* 0x100162c0 t3dGetPolygonNumVertices: how many vertices a polygon has. t3dGetEdgePolygonNumEdges has the same code; the linker kept one
   copy. */
#include "Geom.h"

unsigned int __cdecl t3dGetPolygonNumVertices(T3D_POLYGON* polygon)   /* 0x100162c0 */
{
    return polygon->numVertices;
}
