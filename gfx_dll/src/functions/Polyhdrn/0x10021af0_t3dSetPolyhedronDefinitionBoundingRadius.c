/* 0x10021af0 t3dSetPolyhedronDefinitionBoundingRadius: sets the radius of the sphere around the polyhedron. Gives 0.
   t3dSetSphereListDefinitionBoundingRadius has the same code; the linker kept one copy. */
#include "Polyhdrn.h"

int __cdecl t3dSetPolyhedronDefinitionBoundingRadius(PolyhedronDefinition* definition, float radius)   /* 0x10021af0 */
{
    definition->boundingRadius = radius;
    return 0;
}
