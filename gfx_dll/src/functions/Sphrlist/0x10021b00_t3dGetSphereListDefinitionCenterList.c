/* 0x10021b00 t3dGetSphereListDefinitionCenterList: copies the centers of all spheres to centers, which needs room for
   t3dGetSphereListDefinitionNumSpheres 0x10011cc0 of them. They are places in the actor's own space, at scale 1. Gives 0. Neither the DLL
   nor eqgame calls it. */
#include "Sphrlist.h"

#include <string.h>

int __cdecl t3dGetSphereListDefinitionCenterList(SphereListDefinition* definition, T3D_XYZ* centers)   /* 0x10021b00 */
{
    memcpy(centers, definition->centerList, definition->numSpheres * sizeof(T3D_XYZ));
    return 0;
}
