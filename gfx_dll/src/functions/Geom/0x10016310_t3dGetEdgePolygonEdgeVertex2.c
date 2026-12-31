/* 0x10016310 t3dGetEdgePolygonEdgeVertex2: copies the vertex that one edge (from 0) of an edge polygon ends at to `vertex`. Gives 0, or
   -49858 when there is no such edge. */
#include "Geom.h"

int __cdecl t3dGetEdgePolygonEdgeVertex2(T3D_EDGEPOLYGON* polygon, unsigned int edge, T3D_XYZ* vertex)   /* 0x10016310 */
{
    int result = 0;

    if (edge >= polygon->numEdges)
        result = -49858;
    else
        *vertex = *polygon->edges[edge].vertex2;
    return result;
}
