/* 0x10016280 t3dGetXYEdgeVertex1: copies the vertex that an XY edge begins at to `vertex`. Gives 0. */
#include "Geom.h"

int __cdecl t3dGetXYEdgeVertex1(XYEdge* edge, T3D_XYZ* vertex)   /* 0x10016280 */
{
    *vertex = *edge->vertex1;
    return 0;
}
