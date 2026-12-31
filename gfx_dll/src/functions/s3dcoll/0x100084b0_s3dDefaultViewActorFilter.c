// COMPILE_FLAGS: /O2
/* 0x100084b0 s3dDefaultViewActorFilter: s3dPickObjectOnScreen's actor filter for s3dCollideRaySegmentWithWorldEx: 1 for every actor but the
   one that looks (data). Name as in the Mac client's symbols; it hands the same filter to its ray test. */
#include "World.h"
#include "Zoneapi.h"

int __cdecl s3dDefaultViewActorFilter(T3D_ACTORINSTANCE* actor, unsigned long* data)   /* 0x100084b0 */
{
    return actor != (T3D_ACTORINSTANCE*)data;
}
