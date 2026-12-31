// COMPILE_FLAGS: /O2
/* 0x100032a0 s3dFillDAGSpaceSphere: the moving sphere into a hierarchical sprite part's own space (less its sprite's center), as
   s3dFillActorSpaceSphere 0x10003090 does for an actor: its points by the part's worldToObject / worldToObjectOffset, its radius and distances by the
   part's and the actor's scale, its direction and the nearest hit's normal turned by the part's axes; what it has found so far
   goes with it. */
#include "s3dcoll.h"
#include "Zoneapi.h"
#include "Hsprite.h"

void __cdecl s3dFillDAGSpaceSphere(T3D_DAG* dag, T3D_ACTORINSTANCE* actor, T3D_XYZ* center,
    S3D_COLLSPHERE_INFO* sphere, S3D_COLLSPHERE_INFO* result)   /* 0x100032a0 */
{
    T3D_XYZ p;
    float (*m)[3] = dag->worldToObject;

    result->world = sphere->world;
    result->context = sphere->context;
    p.x = sphere->start.x;
    p.y = sphere->start.y;
    p.z = sphere->start.z;
    result->start.x = p.x * m[0][0] + p.y * m[1][0] + p.z * m[2][0] + dag->worldToObjectOffset.x - center->x;
    result->start.y = p.x * m[0][1] + p.y * m[1][1] + p.z * m[2][1] + dag->worldToObjectOffset.y - center->y;
    result->start.z = p.x * m[0][2] + p.y * m[1][2] + p.z * m[2][2] + dag->worldToObjectOffset.z - center->z;
    p.x = sphere->end.x;
    p.y = sphere->end.y;
    p.z = sphere->end.z;
    result->end.x = p.x * m[0][0] + p.y * m[1][0] + p.z * m[2][0] + dag->worldToObjectOffset.x - center->x;
    result->end.y = p.x * m[0][1] + p.y * m[1][1] + p.z * m[2][1] + dag->worldToObjectOffset.y - center->y;
    result->end.z = p.x * m[0][2] + p.y * m[1][2] + p.z * m[2][2] + dag->worldToObjectOffset.z - center->z;
    result->delta.x = result->end.x - result->start.x;
    result->delta.y = result->end.y - result->start.y;
    result->delta.z = result->end.z - result->start.z;
    result->radius = (dag->inverseScale * (1.0f / actor->scaleFactor)) * sphere->radius;
    result->radiusSquared = result->radius * result->radius;
    result->invRadius = 1.0f / result->radius;
    result->invLength = dag->frameTransform.scale * sphere->invLength * actor->scaleFactor;
    result->hitFraction = sphere->hitFraction;
    m = dag->axes;
    result->direction.x = m[0][0] * sphere->direction.x + m[0][1] * sphere->direction.y + m[0][2] * sphere->direction.z;
    result->direction.y = m[1][0] * sphere->direction.x + m[1][1] * sphere->direction.y + m[1][2] * sphere->direction.z;
    result->direction.z = m[2][0] * sphere->direction.x + m[2][1] * sphere->direction.y + m[2][2] * sphere->direction.z;
    result->hitNormal.x = m[0][0] * sphere->hitNormal.x + m[0][1] * sphere->hitNormal.y + m[0][2] * sphere->hitNormal.z;
    result->hitNormal.y = m[1][0] * sphere->hitNormal.x + m[1][1] * sphere->hitNormal.y + m[1][2] * sphere->hitNormal.z;
    result->hitNormal.z = m[2][0] * sphere->hitNormal.x + m[2][1] * sphere->hitNormal.y + m[2][2] * sphere->hitNormal.z;
    result->actorFilter = sphere->actorFilter;
    result->filterData = sphere->filterData;
}
