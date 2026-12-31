/* 0x100162c0 t3dGetEdgePolygonNumEdges: how many edges an edge polygon has. The DLL exports the same code as t3dGetPolygonNumVertices
   and t3dGetRegionNumberFromRegion too. */
#include "Geom.h"

unsigned int __cdecl t3dGetEdgePolygonNumEdges(T3D_EDGEPOLYGON* polygon)   /* 0x100162c0 */
{
    return polygon->numEdges;
}
