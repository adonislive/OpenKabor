/* 0x1000d210 t3dGetXYEdgeLength: the length of an XY edge. t3dGetActorWorldZ has the same code; the linker kept one copy. */
#include "Geom.h"

float __cdecl t3dGetXYEdgeLength(XYEdge* edge)   /* 0x1000d210 */
{
    return edge->length;
}
