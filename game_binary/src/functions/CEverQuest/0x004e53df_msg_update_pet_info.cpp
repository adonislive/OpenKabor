#include "CPetInfoWnd.h"
#include "Packets.h"   // MsgPetInfo, message 0x4244
#include "EQPlayer.h"
#include "EQPMInfo.h"
#include "EQMisc.h"   // g_bNewUI

// 0x004e53df msg_update_pet_info
// PPC names it, msg_update_pet_info(MsgPetInfo*), the same record; ours was updatePetTargetInfo. Message 0x4244 (Charm).

extern "C" unsigned char g_0x008092d8;        // is_new_ui


void __cdecl msg_update_pet_info(MsgPetInfo* msg)   // 0x004e53df; message 0x4244
{
    unsigned short petId = msg->Owner_ID;   // the owner: its ActorInfo->PetID is set below
    EQPlayer* petEntity;
    if (petId <= 0 || petId >= 5000) {
        petEntity = 0;
    } else {
        petEntity = g_EntityArray[petId];
    }

    unsigned short targetId = msg->Pet_ID;
    EQPlayer* targetEntity;
    if (targetId <= 0 || targetId >= 5000) {
        targetEntity = 0;
    } else {
        targetEntity = g_EntityArray[targetId];
    }

    if (petEntity != 0 && targetEntity != 0 && (char)(targetEntity)->Unknown15C == 0) {
        if (msg->flag == 1) {
            if ((int)(petEntity)->ActorInfo != 0) {
                petEntity->ActorInfo->PetID = (short)(targetEntity)->SpawnId;
            }
        } else if ((int)(petEntity)->ActorInfo != 0) {
            petEntity->ActorInfo->PetID |= -1;
        }

        if (g_bNewUI != 0 && g_pPetInfoWnd != 0) {
            g_pPetInfoWnd->Update(); // 0x0042cd31
        }
    }
}
