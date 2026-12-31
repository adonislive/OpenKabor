/* 0x1005ace0 t3dSetWorldUserData: puts something of the program's own with a world. t3dDestroyWorld 0x10025720 frees it with
   t3dFreeMemory, so it has to be memory of t3dAllocateMemory 0x10081140. Gives 0. t3dSetPCloudFlags has the same code; the linker kept one copy. */
#include "World.h"

int __cdecl t3dSetWorldUserData(T3D_WORLD* world, void* data)   /* 0x1005ace0 */
{
    world->userData = data;
    return 0;
}
