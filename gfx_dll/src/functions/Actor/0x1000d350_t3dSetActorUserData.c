/* 0x1000d350 t3dSetActorUserData: stores a pointer of the caller's with the actor; the DLL only keeps it. Gives 0. */
#include "Actor.h"

int __cdecl t3dSetActorUserData(T3D_ACTORINSTANCE* actor, void* data)   /* 0x1000d350 */
{
    actor->userData = data;
    return 0;
}
