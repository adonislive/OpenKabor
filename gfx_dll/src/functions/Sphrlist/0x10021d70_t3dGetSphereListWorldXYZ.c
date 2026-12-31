/* 0x10021d70 t3dGetSphereListWorldXYZ: where the center of sphere index is in the world: turned as the sphere list's actor is, times both
   scales, and put at the actor's place. Gives 1, or -49858 for an index that is too high and for a sphere list without an actor. Neither
   the DLL nor eqgame calls it. */
#include "Sphrlist.h"

int __cdecl _t3dComputeObjectToWorldCoefficients(T3D_ACTORINSTANCE* actor, float scale, T3D_LOCATION* location);    /* 0x10047820 */

/* Turns, scales and moves a point. The bytes only come out with this as an inline function; the name is ours. */
static __inline void transformPoint(T3D_XYZ* out, T3D_XYZ* in, float (*m)[3], float scale, T3D_XYZ* position)
{
    out->x = ((in->x * m[0][0]) + (in->y * m[1][0]) + (in->z * m[2][0])) * scale + position->x;
    out->y = ((in->x * m[0][1]) + (in->y * m[1][1]) + (in->z * m[2][1])) * scale + position->y;
    out->z = ((in->x * m[0][2]) + (in->y * m[1][2]) + (in->z * m[2][2])) * scale + position->z;
}

int __cdecl t3dGetSphereListWorldXYZ(T3D_SPHERELISTINSTANCE* list, unsigned int index, T3D_XYZ* location)   /* 0x10021d70 */
{
    SphereListDefinition* definition = list->definition;
    T3D_ACTORINSTANCE* actor;
    int result;

    if (index >= definition->numSpheres)
        return -49858;
    actor = list->actor;
    if (!actor)
        return -49858;
    result = _t3dComputeObjectToWorldCoefficients(actor, actor->scaleFactor, &actor->location);
    if (result < 0)
        return -49858;
    transformPoint(location, &definition->centerList[index], actor->axes, list->scaleFactor * actor->scaleFactor, &actor->location.position);
    return result;
}
