/* 0x1000d200 t3dGetPolyhedronDefinitionBoundingRadius: the radius of a sphere around the polyhedron, as it was given to
   t3dDefinePolyhedron 0x1001e860 or t3dSetPolyhedronDefinitionBoundingRadius 0x10021af0: for scale 1. t3dGetActorWorldY has the same
   code; the linker kept one copy. */
#include "Polyhdrn.h"

float __cdecl t3dGetPolyhedronDefinitionBoundingRadius(PolyhedronDefinition* definition)   /* 0x1000d200 */
{
    return definition->boundingRadius;
}
