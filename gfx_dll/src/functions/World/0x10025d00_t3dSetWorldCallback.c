/* 0x10025d00 t3dSetWorldCallback: sets the function that gets the messages to a world; 0: one that does nothing. Gives 0. */
#include "World.h"

int __cdecl t3dAIStubCallback(T3D_DATATYPE* message, T3D_WORLD* world, void* object);  /* 0x1000e860 */

int __cdecl t3dSetWorldCallback(T3D_WORLD* world, AICallback callback)   /* 0x10025d00 */
{
    if (callback)
        world->callback = callback;
    else
        world->callback = t3dAIStubCallback;
    return 0;
}
