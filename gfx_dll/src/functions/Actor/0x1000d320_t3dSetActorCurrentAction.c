/* 0x1000d320 t3dSetActorCurrentAction: puts the actor into another action of its definition. Gives 0, or -49858 when there is no such action. */
#include "Actor.h"

int __cdecl t3dSetActorCurrentAction(T3D_ACTORINSTANCE* actor, unsigned int action)   /* 0x1000d320 */
{
    T3D_ACTORDEFINITION* definition = actor->definition;
    int result = 0;

    if (action >= definition->numActions)
        result = -49858;
    else {
        actor->currentAction = action;
        actor->action = &definition->actions[action];
    }
    return result;
}
