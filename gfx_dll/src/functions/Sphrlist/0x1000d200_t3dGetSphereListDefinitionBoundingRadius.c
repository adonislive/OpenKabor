/* 0x1000d200 t3dGetSphereListDefinitionBoundingRadius: the radius of a sphere around all the spheres, as it was given to
   t3dDefineSphereList 0x100217b0 or t3dSetSphereListDefinitionBoundingRadius 0x10021af0: for scale 1. t3dGetActorWorldY has the same
   code; the linker kept one copy. */
#include "Sphrlist.h"

float __cdecl t3dGetSphereListDefinitionBoundingRadius(SphereListDefinition* definition)   /* 0x1000d200 */
{
    return definition->boundingRadius;
}
