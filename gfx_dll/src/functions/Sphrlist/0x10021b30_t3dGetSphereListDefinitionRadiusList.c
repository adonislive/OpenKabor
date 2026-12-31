/* 0x10021b30 t3dGetSphereListDefinitionRadiusList: copies the radii of all spheres to radii, which needs room for
   t3dGetSphereListDefinitionNumSpheres 0x10011cc0 of them. Gives 0. Neither the DLL nor eqgame calls it. */
#include "Sphrlist.h"

#include <string.h>

int __cdecl t3dGetSphereListDefinitionRadiusList(SphereListDefinition* definition, float* radii)   /* 0x10021b30 */
{
    memcpy(radii, definition->radiusList, definition->numSpheres * sizeof(float));
    return 0;
}
