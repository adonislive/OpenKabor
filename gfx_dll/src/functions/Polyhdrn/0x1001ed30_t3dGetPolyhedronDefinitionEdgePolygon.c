/* 0x1001ed30 t3dGetPolyhedronDefinitionEdgePolygon: polygon index of a definition, the definition's own and not a copy, or 0 for an index
   that is too high. Neither the DLL nor eqgame calls it. */
#include "Polyhdrn.h"

T3D_EDGEPOLYGON* __cdecl t3dGetPolyhedronDefinitionEdgePolygon(PolyhedronDefinition* definition, unsigned int index)   /* 0x1001ed30 */
{
    if (index >= definition->numEdgePolygons)
        return 0;
    return &definition->edgePolygons[index];
}
