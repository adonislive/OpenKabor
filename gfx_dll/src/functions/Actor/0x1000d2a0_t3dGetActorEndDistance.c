/* 0x1000d2a0 t3dGetActorEndDistance: gives the distance up to which one level of detail of one action is used, or 0 when there is no such action
   or level. The level keeps its square. */
#include "Actor.h"

float __cdecl t3dGetActorEndDistance(T3D_ACTORINSTANCE* actor, unsigned int action, unsigned int level)   /* 0x1000d2a0 */
{
    float distance = 0.0f;

    if (actor->type == 0x18 && action < actor->definition->numActions && level < actor->definition->actions[action].numLevelsOfDetail)
        distance = t3dFloatSqrt(actor->definition->actions[action].levelsOfDetail[level].endDistance);
    return distance;
}
