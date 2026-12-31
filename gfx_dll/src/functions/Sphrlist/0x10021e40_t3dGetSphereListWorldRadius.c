/* 0x10021e40 t3dGetSphereListWorldRadius: the radius of sphere index in the world: the definition's, times the scales of the sphere list
   and its actor. Gives 0, or -49858 for an index that is too high and for a sphere list without an actor. Neither the DLL nor eqgame
   calls it. */
#include "Sphrlist.h"

int __cdecl t3dGetSphereListWorldRadius(T3D_SPHERELISTINSTANCE* list, unsigned int index, float* radius)   /* 0x10021e40 */
{
    if (index >= list->definition->numSpheres)
        return -49858;
    if (!list->actor)
        return -49858;
    *radius = (list->actor->scaleFactor * list->scaleFactor) * list->definition->radiusList[index];
    return 0;
}
