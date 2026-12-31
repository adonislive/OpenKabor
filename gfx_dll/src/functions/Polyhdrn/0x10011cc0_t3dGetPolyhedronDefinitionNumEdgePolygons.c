/* 0x10011cc0 t3dGetPolyhedronDefinitionNumEdgePolygons: how many polygons a definition has. t3dGetCompositeSpriteCurrentFrame has the
   same code; the linker kept one copy. */
#include "Polyhdrn.h"

unsigned int __cdecl t3dGetPolyhedronDefinitionNumEdgePolygons(PolyhedronDefinition* definition)   /* 0x10011cc0 */
{
    return definition->numEdgePolygons;
}
