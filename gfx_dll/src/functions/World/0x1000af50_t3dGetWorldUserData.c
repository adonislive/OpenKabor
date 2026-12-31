/* 0x1000af50 t3dGetWorldUserData: what the program has put with a world (t3dSetWorldUserData 0x1005ace0).
   t3dGet3DSpriteCollisionVolume has the same code; the linker kept one copy. */
#include "World.h"

void* __cdecl t3dGetWorldUserData(T3D_WORLD* world)   /* 0x1000af50 */
{
    return world->userData;
}
