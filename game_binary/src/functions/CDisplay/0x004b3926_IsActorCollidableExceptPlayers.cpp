
// 0x004b3926 IsActorCollidableExceptPlayers
// Our code's name; no Mac or PPC name is tied to it. It is the actor filter GenericSphereColl 0x004b3c45 passes (a free
// function, not a CDisplay member); the file name and the label were IsActorCollidable_callback.

#include "EQGfx_Dx8.h"   // t3dGetActorCollisionVolume, t3dGetActorUserData

int __cdecl IsActorCollidableExceptPlayers(int actorId, int unused)   // 0x004b3926
{
    int collisionVolume = t3dGetActorCollisionVolume(actorId);   // 0x007f99b0
    int actorType = t3dGetActorUserData(actorId);   // 0x007f99d0
    if ((unsigned int)actorType > 0x10) {
        char val = *(char*)actorType;
        if (val == 1 || val == 3) {
            return 0;
        }
    }
    return *(int*)collisionVolume == 0x2e;
}
