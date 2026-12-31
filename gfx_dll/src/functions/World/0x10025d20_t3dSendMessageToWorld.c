/* 0x10025d20 t3dSendMessageToWorld: calls a world's callback with a message. Gives what the callback gives. */
#include "World.h"

int __cdecl t3dSendMessageToWorld(T3D_WORLD* world, T3D_DATATYPE* message)   /* 0x10025d20 */
{
    return world->callback(message, world, world);
}
