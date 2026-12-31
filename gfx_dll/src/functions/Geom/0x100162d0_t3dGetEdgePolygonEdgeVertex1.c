/* 0x100162d0 t3dGetEdgePolygonEdgeVertex1: copies the vertex that one edge (from 0) of an edge polygon begins at to `vertex`. Gives 0,
   or -49858 when there is no such edge. */
#include "Geom.h"

int __cdecl t3dGetEdgePolygonEdgeVertex1(T3D_EDGEPOLYGON* polygon, unsigned int edge, T3D_XYZ* vertex)   /* 0x100162d0 */
{
    int result = 0;

    if (edge >= polygon->numEdges)
        result = -49858;
    else
        *vertex = *polygon->edges[edge].vertex1;
    return result;
}
