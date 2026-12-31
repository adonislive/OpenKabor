// COMPILE_FLAGS: /O2
/* 0x100034f0 s3dFillActorSpaceRay: a ray into an actor's own space (less its sprite's center), for testing it against the
   sprite's faces (s3dCollideRayWithRegion 0x10005a40); what it has found so far goes with it; the filters' data (filterData), the
   direction and invLength do not. That the data is left out is the DLL's own mistake (s3dFillActorSpaceSphere 0x10003090 copies it): a
   render method filter is handed what ActorRayInfo has there, 0. It has no effect with the DLL's two such filters (s3dPickingRenderMethodFilter
   0x100084e0, t3dComputeLinearParticleCollisionRenderMethodFilter_T3D 0x1005c6e0): they don't read it. */
#include "s3dcoll.h"
#include "Zoneapi.h"

void __cdecl s3dFillActorSpaceRay(T3D_ACTORINSTANCE* actor, T3D_XYZ* center, S3D_COLLRAY_INFO* ray, S3D_COLLRAY_INFO* result)   /* 0x100034f0 */
{
    T3D_XYZ d;
    float (*m)[3] = actor->worldToObject;

    result->world = ray->world;
    result->context = ray->context;
    result->testAllFaces = ray->testAllFaces;
    result->hitActor = ray->hitActor;
    result->hitSprite = ray->hitSprite;
    result->hitFraction = ray->hitFraction;
    result->hitFace = ray->hitFace;
    result->renderMethodFilter = ray->renderMethodFilter;
    result->actor = actor;
    d.x = ray->start.x - actor->location.position.x;
    d.y = ray->start.y - actor->location.position.y;
    d.z = ray->start.z - actor->location.position.z;
    result->start.x = d.x * m[0][0] + (d.y * m[1][0] + d.z * m[2][0]) - center->x;
    result->start.y = d.x * m[0][1] + d.y * m[1][1] + d.z * m[2][1] - center->y;
    result->start.z = d.x * m[0][2] + d.y * m[1][2] + d.z * m[2][2] - center->z;
    d.x = ray->end.x - actor->location.position.x;
    d.y = ray->end.y - actor->location.position.y;
    d.z = ray->end.z - actor->location.position.z;
    result->end.x = d.x * m[0][0] + (d.y * m[1][0] + d.z * m[2][0]) - center->x;
    result->end.y = d.x * m[0][1] + d.y * m[1][1] + d.z * m[2][1] - center->y;
    result->end.z = d.x * m[0][2] + d.y * m[1][2] + d.z * m[2][2] - center->z;
    result->delta.x = result->end.x - result->start.x;
    result->delta.y = result->end.y - result->start.y;
    result->delta.z = result->end.z - result->start.z;
}
