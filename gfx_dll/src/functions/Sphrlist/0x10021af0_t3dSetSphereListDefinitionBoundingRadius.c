/* 0x10021af0 t3dSetSphereListDefinitionBoundingRadius: sets the radius of the sphere around all the spheres. Gives 0.
   t3dSetSphereListScaleFactor, two functions for polyhedrons and t3dSetXYZSphylinderRadius have the same code; the linker kept one copy. */
#include "Sphrlist.h"

int __cdecl t3dSetSphereListDefinitionBoundingRadius(SphereListDefinition* definition, float radius)   /* 0x10021af0 */
{
    definition->boundingRadius = radius;
    return 0;
}
