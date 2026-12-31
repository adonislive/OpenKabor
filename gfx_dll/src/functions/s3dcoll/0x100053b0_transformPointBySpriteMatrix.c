// COMPILE_FLAGS: /O2
/* 0x100053b0 transformPointBySpriteMatrix: a point in a hierarchical sprite part's own space, put into the world by the part's scaled axes
   and its place. */
#include "Hsprite.h"

void __cdecl transformPointBySpriteMatrix(T3D_DAG* dag, T3D_XYZ* point, T3D_XYZ* result)   /* 0x100053b0 */
{
    float x = point->x;
    float y = point->y;
    float z = point->z;

    result->x = x * dag->objectToWorld[0][0] + y * dag->objectToWorld[1][0] + z * dag->objectToWorld[2][0] + dag->position.x;
    result->y = x * dag->objectToWorld[0][1] + y * dag->objectToWorld[1][1] + z * dag->objectToWorld[2][1] + dag->position.y;
    result->z = x * dag->objectToWorld[0][2] + y * dag->objectToWorld[1][2] + z * dag->objectToWorld[2][2] + dag->position.z;
}
