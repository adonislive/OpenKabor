/* 0x10014aa0 t3dGetPolyhedronDefinitionNumVertices: how many vertices a definition has. s3dGetDMRGBTrackNumCycles has the same code; the
   linker kept one copy. */
#include "Polyhdrn.h"

unsigned int __cdecl t3dGetPolyhedronDefinitionNumVertices(PolyhedronDefinition* definition)   /* 0x10014aa0 */
{
    return definition->numVertices;
}
