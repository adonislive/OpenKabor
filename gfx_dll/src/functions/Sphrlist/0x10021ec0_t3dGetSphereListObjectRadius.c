/* 0x10021ec0 t3dGetSphereListObjectRadius: the radius of sphere index as the definition has it, at scale 1. Gives 0, or -49858 for an
   index that is too high. Neither the DLL nor eqgame calls it. */
#include "Sphrlist.h"

int __cdecl t3dGetSphereListObjectRadius(T3D_SPHERELISTINSTANCE* list, unsigned int index, float* radius)   /* 0x10021ec0 */
{
    if (index >= list->definition->numSpheres)
        return -49858;
    *radius = list->definition->radiusList[index];
    return 0;
}
