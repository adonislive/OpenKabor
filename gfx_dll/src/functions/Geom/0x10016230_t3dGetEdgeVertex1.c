/* 0x10016230 t3dGetEdgeVertex1: copies the vertex that an edge begins at to `vertex`. Gives 0. */
#include "Geom.h"

int __cdecl t3dGetEdgeVertex1(T3D_EDGE* edge, T3D_XYZ* vertex)   /* 0x10016230 */
{
    *vertex = *edge->vertex1;
    return 0;
}
