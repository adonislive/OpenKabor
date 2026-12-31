/* 0x100162a0 t3dGetXYEdgeVertex2: copies the vertex that an XY edge ends at to `vertex`. Gives 0. */
#include "Geom.h"

int __cdecl t3dGetXYEdgeVertex2(XYEdge* edge, T3D_XYZ* vertex)   /* 0x100162a0 */
{
    *vertex = *edge->vertex2;
    return 0;
}
