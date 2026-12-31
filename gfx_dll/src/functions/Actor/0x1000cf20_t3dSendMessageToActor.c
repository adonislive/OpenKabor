/* 0x1000cf20 t3dSendMessageToActor: calls the callback of the actor's definition with a message, and gives what it gave. */
#include "Actor.h"

int __cdecl t3dSendMessageToActor(T3D_WORLD* world, T3D_ACTORINSTANCE* actor, T3D_DATATYPE* message)   /* 0x1000cf20 */
{
    return actor->definition->callback(message, world, actor);
}
