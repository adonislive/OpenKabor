/* 0x1000d1c0 t3dGetActorUserData: gives what the caller stored with the actor (t3dSetActorUserData 0x1000d350). */
#include "Actor.h"

void* __cdecl t3dGetActorUserData(T3D_ACTORINSTANCE* actor)   /* 0x1000d1c0 */
{
    return actor->userData;
}
