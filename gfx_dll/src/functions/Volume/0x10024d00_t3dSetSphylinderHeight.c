/* 0x10024d00 t3dSetSphylinderHeight: sets a sphylinder's height; an actor it belongs to gets its matrices made again (flag 0x20000000). Gives 0.
   t3dSetSphereRadius has the same code; the linker kept one copy. */
#include "Object.h"
#include "Volume.h"

int __cdecl t3dSetSphylinderHeight(Sphylinder* sphylinder, float height)   /* 0x10024d00 */
{
    sphylinder->height = height;
    if (sphylinder->owner && sphylinder->owner->type == 0x18)
        sphylinder->owner->flags |= 0x20000000;
    return 0;
}
