/* 0x10024df0 t3dSetSphylinderRadius: sets a sphylinder's radius; an actor it belongs to gets its matrices made again (flag 0x20000000).
   Gives 0. */
#include "Object.h"
#include "Volume.h"

int __cdecl t3dSetSphylinderRadius(Sphylinder* sphylinder, float radius)   /* 0x10024df0 */
{
    sphylinder->radius = radius;
    if (sphylinder->owner && sphylinder->owner->type == 0x18)
        sphylinder->owner->flags |= 0x20000000;
    return 0;
}
