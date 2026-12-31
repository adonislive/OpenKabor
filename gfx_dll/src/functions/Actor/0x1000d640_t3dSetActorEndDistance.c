/* 0x1000d640 t3dSetActorEndDistance: sets the distance up to which one level of detail of one action is used, for all actors of the definition.
   Gives 0, or -49858 when there is no such action or level, or for the last level, which has no end. */
#include "Actor.h"

int __cdecl t3dSetActorEndDistance(T3D_ACTORINSTANCE* actor, unsigned int action, unsigned int level, float distance)   /* 0x1000d640 */
{
    int result = -49858;

    if (actor->type == 0x18 && action < actor->definition->numActions && level < actor->definition->actions[action].numLevelsOfDetail - 1) {
        actor->definition->actions[action].levelsOfDetail[level].endDistance = distance * distance;
        result = 0;
    }
    return result;
}
