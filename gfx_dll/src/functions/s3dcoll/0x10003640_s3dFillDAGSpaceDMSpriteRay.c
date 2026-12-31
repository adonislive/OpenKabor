// COMPILE_FLAGS: /O2
/* 0x10003640 s3dFillDAGSpaceDMSpriteRay: a ray into one part of a hierarchical sprite's own space (less its DM sprite's center), for
   testing it against that sprite's faces (s3dCollideRayWithHSprite 0x10006130); what it has found so far goes with it; the filters' data
   (filterData), the direction and invLength do not. That the data is left out is the DLL's own mistake (s3dFillDAGSpaceSphere
   0x100032a0 copies it): a render method filter is handed whatever stands there. It has no effect with the DLL's two such filters
   (s3dPickingRenderMethodFilter 0x100084e0, t3dComputeLinearParticleCollisionRenderMethodFilter_T3D 0x1005c6e0): they don't read it. */
#include "s3dcoll.h"
#include "Zoneapi.h"
#include "Dmsprite.h"
#include "Hsprite.h"

void __cdecl s3dFillDAGSpaceDMSpriteRay(T3D_DAG* dag, S3D_DMSPRITEINSTANCE* sprite, T3D_ACTORINSTANCE* actor, S3D_COLLRAY_INFO* ray,
    S3D_COLLRAY_INFO* result)   /* 0x10003640 */
{
    float (*m)[3] = dag->worldToObject;
    T3D_XYZ p;

    result->world = ray->world;
    result->context = ray->context;
    result->testAllFaces = ray->testAllFaces;
    result->hitActor = ray->hitActor;
    result->hitSprite = ray->hitSprite;
    result->hitFraction = ray->hitFraction;
    result->hitFace = ray->hitFace;
    result->actor = actor;
    result->renderMethodFilter = ray->renderMethodFilter;
    p.x = ray->start.x;
    p.y = ray->start.y;
    p.z = ray->start.z;
    result->start.x = p.x * m[0][0] + (p.y * m[1][0] + p.z * m[2][0])
        + dag->worldToObjectOffset.x - sprite->centerOffset.x;
    result->start.y = p.x * m[0][1] + p.y * m[1][1] + p.z * m[2][1]
        + dag->worldToObjectOffset.y - sprite->centerOffset.y;
    result->start.z = p.x * m[0][2] + p.y * m[1][2] + p.z * m[2][2]
        + dag->worldToObjectOffset.z - sprite->centerOffset.z;
    p.x = ray->end.x;
    p.y = ray->end.y;
    p.z = ray->end.z;
    result->end.x = p.x * m[0][0] + (p.y * m[1][0] + p.z * m[2][0])
        + dag->worldToObjectOffset.x - sprite->centerOffset.x;
    result->end.y = p.x * m[0][1] + p.y * m[1][1] + p.z * m[2][1]
        + dag->worldToObjectOffset.y - sprite->centerOffset.y;
    result->end.z = p.x * m[0][2] + p.y * m[1][2] + p.z * m[2][2]
        + dag->worldToObjectOffset.z - sprite->centerOffset.z;
    result->delta.x = result->end.x - result->start.x;
    result->delta.y = result->end.y - result->start.y;
    result->delta.z = result->end.z - result->start.z;
}
