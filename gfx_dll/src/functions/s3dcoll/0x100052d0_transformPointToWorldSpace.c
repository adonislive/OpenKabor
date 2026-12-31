// COMPILE_FLAGS: /O2
/* 0x100052d0 transformPointToWorldSpace: a point in an actor's own space, put into the world: by its scaled axes (brought up to date
   first) and its position; the position alone for the point (0, 0, 0), and then the axes are not brought up to date. */
#include "World.h"
#include "Zoneapi.h"

int __cdecl _t3dComputeObjectToWorldCoefficients(T3D_ACTORINSTANCE* actor, float scale, T3D_LOCATION* location);   /* 0x10047820 */

void __cdecl transformPointToWorldSpace(T3D_ACTORINSTANCE* actor, T3D_XYZ* point, T3D_XYZ* result)   /* 0x100052d0 */
{
    if (point->x == 0.0f && point->y == 0.0f && point->z == 0.0f) {
        result->x = actor->location.position.x;
        result->y = actor->location.position.y;
        result->z = actor->location.position.z;
        return;
    }
    _t3dComputeObjectToWorldCoefficients(actor, actor->scaleFactor, &actor->location);
    result->x = actor->objectToWorld[0][0] * point->x + actor->objectToWorld[1][0] * point->y
        + actor->objectToWorld[2][0] * point->z + actor->location.position.x;
    result->y = actor->objectToWorld[0][1] * point->x + actor->objectToWorld[1][1] * point->y
        + actor->objectToWorld[2][1] * point->z + actor->location.position.y;
    result->z = actor->objectToWorld[0][2] * point->x + actor->objectToWorld[1][2] * point->y
        + actor->objectToWorld[2][2] * point->z + actor->location.position.z;
}
