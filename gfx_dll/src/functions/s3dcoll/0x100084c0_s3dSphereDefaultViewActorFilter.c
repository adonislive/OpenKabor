// COMPILE_FLAGS: /O2
/* 0x100084c0 s3dSphereDefaultViewActorFilter: s3dPickObjectOnScreen's actor filter for its second ray test: 2 (only its bounding
   sphere is tested) for the actors whose userData is above 0x11, 0 (left out) for the others and for the one that looks (data). Name as in
   the Mac client's symbols (the same body; it sits there between s3dDefaultViewActorFilter and s3dPickingRenderMethodFilter, as here). */
#include "World.h"
#include "Zoneapi.h"

int __cdecl s3dSphereDefaultViewActorFilter(T3D_ACTORINSTANCE* actor, unsigned long* data)   /* 0x100084c0 */
{
    if (actor == (T3D_ACTORINSTANCE*)data)
        return 0;
    return actor->userData > 0x11 ? 2 : 0;
}
