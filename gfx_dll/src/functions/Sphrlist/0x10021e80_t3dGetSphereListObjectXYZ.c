/* 0x10021e80 t3dGetSphereListObjectXYZ: the center of sphere index as the definition has it, in the actor's own space at scale 1. Gives
   0, or -49858 for an index that is too high. Neither the DLL nor eqgame calls it. */
#include "Sphrlist.h"

int __cdecl t3dGetSphereListObjectXYZ(T3D_SPHERELISTINSTANCE* list, unsigned int index, T3D_XYZ* center)   /* 0x10021e80 */
{
    if (index >= list->definition->numSpheres)
        return -49858;
    *center = list->definition->centerList[index];
    return 0;
}
