#include "CDisplay.h"

// 0x004b3848 ActorFilterIgnoringRider
// Our code's name; no Mac or PPC name is tied to it. It is one of the two actor filters MovePlayer 0x00504765 chooses between
// (the other is ActorFilter 0x004b37d9); the file was named by its address. (The label's old note: 146 bytes; break, then
// return 1 after the switch.)

#include "EQGfx_Dx8.h"   // t3dIsActorInvisible, t3dGetActorUserData

#include "EQPlayer.h"
#include "EQPMInfo.h"
#include "EQSwitch.h"

int __cdecl ActorFilterIgnoringRider(int actorId, int mover)   // 0x004b3848
{
    int actor = t3dGetActorUserData(actorId);   // 0x007f99d0
    if ((unsigned int)actor > 0x10) {
        switch (*(unsigned char*)actor) {
        case 3:
            if (((EQPlayer*)actor)->Type > 1) return 0;
            {
                EQPMInfo** p = &((EQPlayer*)actor)->ActorInfo;
                if (t3dIsActorInvisible((int)(*p)->ActorInstance) != 0) {   // 0x007f9a74
                    if ((unsigned int)(g_pDisplay->GameTimeMs
                                     - (*p)->LastRenderTime) > 0x2ee0) return 0;
                }
            }
            if (mover == 0) break;
            if (((EQPlayer*)mover)->StructType != 3) break;
            {
                EQPMInfo* field84 = ((EQPlayer*)mover)->ActorInfo;
                if (field84 == 0) break;
                if (actor != (int)field84->Rider) break;
            }
            return 0;
    // case 5: the actor's user data is an EQSwitch (its ObjectType is 5); traps 0x32 and 0x33 don't count
        case 5:
            if (((EQSwitch*)actor)->SwitchType == 0x32) return 0;
            if (((EQSwitch*)actor)->SwitchType != 0x33) break;
            return 0;
        }
    }
    return 1;
}
