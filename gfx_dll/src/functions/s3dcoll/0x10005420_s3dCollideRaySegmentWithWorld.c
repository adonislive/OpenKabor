// COMPILE_FLAGS: /O2
/* 0x10005420 s3dCollideRaySegmentWithWorld (exported): s3dCollideRaySegmentWithWorldEx 0x10005460 with its testActors at 1. */
#include "s3dcoll.h"

int __cdecl s3dCollideRaySegmentWithWorld(T3D_WORLD* world, CollisionContext* context, T3D_XYZ* start,
    T3D_XYZ* end, int stopFlags, int testAllFaces, ActorFilterFunc actorFilter, RenderMethodFilterFunc renderMethodFilter,
    unsigned long* data, struct S3D_RAYCOLLISION* collision)   /* 0x10005420 */
{
    return s3dCollideRaySegmentWithWorldEx(world, context, start, end, stopFlags, testAllFaces, 1, actorFilter, renderMethodFilter, data, collision);
}
