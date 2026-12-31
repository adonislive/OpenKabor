/* 0x10024d00 t3dSetSphereRadius: sets a sphere's radius; an actor it belongs to gets its matrices made again (flag 0x20000000). Gives 0.
   t3dSetSphylinderHeight has the same code; the linker kept one copy. */
#include "Object.h"
#include "Volume.h"

int __cdecl t3dSetSphereRadius(Sphere* sphere, float radius)   /* 0x10024d00 */
{
    sphere->radius = radius;
    if (sphere->owner && sphere->owner->type == 0x18)
        sphere->owner->flags |= 0x20000000;
    return 0;
}
