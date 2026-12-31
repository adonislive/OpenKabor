/* 0x1000e860 t3dAIStubCallback: does nothing with the message and gives 0. A world or an actor definition made without a callback gets this
   one (t3dCreateWorld 0x10025680, t3dSetWorldCallback 0x10025d00, _t3dDefineActor 0x1000b760). */
#include "Ai.h"

int __cdecl t3dAIStubCallback(T3D_DATATYPE* message, T3D_WORLD* world, void* object)   /* 0x1000e860 */
{
    return 0;
}
