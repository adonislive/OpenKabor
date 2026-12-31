/* 0x10016270 t3dGetEdgeLength: the length of an edge. The DLL exports the same code as t3dGetSphylinderRadius too. */
#include "Geom.h"

float __cdecl t3dGetEdgeLength(T3D_EDGE* edge)   /* 0x10016270 */
{
    return edge->length;
}
