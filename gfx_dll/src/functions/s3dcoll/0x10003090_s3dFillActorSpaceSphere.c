// COMPILE_FLAGS: /O2
/* 0x10003090 s3dFillActorSpaceSphere: the moving sphere into an actor's own space (less its sprite's center), for testing it against
   the sprite's faces: its points by the actor's worldToObject, its radius and distances by its scale, its direction and the nearest hit's
   normal turned by its axes; what it has found so far goes with it. */
#include "s3dcoll.h"
#include "Zoneapi.h"

void __cdecl s3dFillActorSpaceSphere(T3D_ACTORINSTANCE* actor, T3D_XYZ* center, S3D_COLLSPHERE_INFO* sphere,
    S3D_COLLSPHERE_INFO* result)   /* 0x10003090 */
{
    T3D_XYZ d;
    float (*m)[3] = actor->worldToObject;

    result->world = sphere->world;
    result->context = sphere->context;
    d.x = sphere->start.x - actor->location.position.x;
    d.y = sphere->start.y - actor->location.position.y;
    d.z = sphere->start.z - actor->location.position.z;
    result->start.x = d.x * m[0][0] + d.y * m[1][0] + d.z * m[2][0] - center->x;
    result->start.y = d.x * m[0][1] + d.y * m[1][1] + d.z * m[2][1] - center->y;
    result->start.z = d.x * m[0][2] + d.y * m[1][2] + d.z * m[2][2] - center->z;
    d.x = sphere->end.x - actor->location.position.x;
    d.y = sphere->end.y - actor->location.position.y;
    d.z = sphere->end.z - actor->location.position.z;
    result->end.x = d.x * m[0][0] + d.y * m[1][0] + d.z * m[2][0] - center->x;
    result->end.y = d.x * m[0][1] + d.y * m[1][1] + d.z * m[2][1] - center->y;
    result->end.z = d.x * m[0][2] + d.y * m[1][2] + d.z * m[2][2] - center->z;
    result->delta.x = result->end.x - result->start.x;
    result->delta.y = result->end.y - result->start.y;
    result->delta.z = result->end.z - result->start.z;
    result->radius = (1.0f / actor->scaleFactor) * sphere->radius;
    result->radiusSquared = result->radius * result->radius;
    result->invRadius = 1.0f / result->radius;
    result->invLength = sphere->invLength * actor->scaleFactor;
    result->hitFraction = sphere->hitFraction;
    m = actor->axes;
    result->direction.x = m[0][0] * sphere->direction.x + m[0][1] * sphere->direction.y + m[0][2] * sphere->direction.z;
    result->direction.y = m[1][0] * sphere->direction.x + m[1][1] * sphere->direction.y + m[1][2] * sphere->direction.z;
    result->direction.z = m[2][0] * sphere->direction.x + m[2][1] * sphere->direction.y + m[2][2] * sphere->direction.z;
    result->hitNormal.x = m[0][0] * sphere->hitNormal.x + m[0][1] * sphere->hitNormal.y + m[0][2] * sphere->hitNormal.z;
    result->hitNormal.y = m[1][0] * sphere->hitNormal.x + m[1][1] * sphere->hitNormal.y + m[1][2] * sphere->hitNormal.z;
    result->hitNormal.z = m[2][0] * sphere->hitNormal.x + m[2][1] * sphere->hitNormal.y + m[2][2] * sphere->hitNormal.z;
    result->actorFilter = sphere->actorFilter;
    result->filterData = sphere->filterData;
}
