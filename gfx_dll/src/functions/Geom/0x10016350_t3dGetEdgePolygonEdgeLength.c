/* 0x10016350 t3dGetEdgePolygonEdgeLength: the length of one edge (from 0) of an edge polygon, or 0 when there is no such edge. */
#include "Geom.h"

float __cdecl t3dGetEdgePolygonEdgeLength(T3D_EDGEPOLYGON* polygon, unsigned int edge)   /* 0x10016350 */
{
    if (edge >= polygon->numEdges)
        return 0.0f;
    return polygon->edges[edge].length;
}
