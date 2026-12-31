/* 0x10016250 t3dGetEdgeVertex2: copies the vertex that an edge ends at to `vertex`. Gives 0. */
#include "Geom.h"

int __cdecl t3dGetEdgeVertex2(T3D_EDGE* edge, T3D_XYZ* vertex)   /* 0x10016250 */
{
    *vertex = *edge->vertex2;
    return 0;
}
