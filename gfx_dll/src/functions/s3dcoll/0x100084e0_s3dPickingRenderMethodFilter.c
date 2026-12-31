// COMPILE_FLAGS: /O2
/* 0x100084e0 s3dPickingRenderMethodFilter: s3dPickObjectOnScreen's render method filter for s3dCollideRaySegmentWithWorldEx: 1 for a method
   that draws solidly (its low two bits set), but for the world (no actor) not for what can be seen through or is added to the picture
   (0x1100000), and for an actor not for a texture with holes (0x80) nor when the actor is invisible; else 0. Name as in the Mac client's
   symbols; it hands the same filter to its ray test. */
#include "World.h"
#include "Zoneapi.h"

int __cdecl t3dIsActorInvisible(T3D_ACTORINSTANCE* actor);   /* 0x1001a210 */

int __cdecl s3dPickingRenderMethodFilter(T3D_ACTORINSTANCE* actor, unsigned long method, unsigned long* data)   /* 0x100084e0 */
{
    if (!actor) {
        if ((method & 3) == 3 && !(method & 0x1100000))
            return 1;
    } else {
        if ((method & 3) == 3 && !(method & 0x80))
            return !t3dIsActorInvisible(actor);
    }
    return 0;
}
