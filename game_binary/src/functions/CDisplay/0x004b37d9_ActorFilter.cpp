#include "CDisplay.h"

// 0x004b37d9 ActorFilter
// Our code's name; no Mac or PPC name is tied to it. It is the actor filter GenericSphereColl 0x004b3c45, MoveMissile
// 0x00503b12 and MovePlayer 0x00504765 pass; the file was named by its address. (The label's old note: the helper right
// after DefaultCollsnCallback 0x004b37c7, 111 bytes.)

#include "EQGfx_Dx8.h"   // t3dIsActorInvisible, t3dGetActorUserData

#include "EQPlayer.h"
#include "EQPMInfo.h"
#include "EQSwitch.h"

int __cdecl ActorFilter(int actorId)   // 0x004b37d9
{
    int actor = t3dGetActorUserData(actorId);   // 0x007f99d0
    if ((unsigned int)actor <= 0x10) goto ret_one;
    switch (*(unsigned char*)actor) {
    case 3:
        if (((EQPlayer*)actor)->Type > 1) return 0;
        {
            EQPMInfo** p = &((EQPlayer*)actor)->ActorInfo;
            if (t3dIsActorInvisible((int)(*p)->ActorInstance) == 0) goto ret_one;   // 0x007f9a74
            if ((unsigned int)(g_pDisplay->GameTimeMs
                             - (*p)->LastRenderTime) > 0x2ee0) return 0;
        }
        goto ret_one;
    // case 5: the actor's user data is an EQSwitch (its ObjectType is 5); traps 0x32 and 0x33 don't count
    case 5:
        if (((EQSwitch*)actor)->SwitchType == 0x32) return 0;
        if (((EQSwitch*)actor)->SwitchType == 0x33) return 0;
        goto ret_one;
    }
ret_one:
    return 1;
}
