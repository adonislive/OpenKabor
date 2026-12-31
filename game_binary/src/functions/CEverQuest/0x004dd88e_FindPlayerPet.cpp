#include "EQPlayer.h"
#include "EQPMInfo.h"

// 0x004dd88e FindPlayerPet
// Our code's name (since); the file name and the label were msg_eq_netplayer_petRelated.

extern "C" void __cdecl FindPlayerPet(int player) {   // 0x004dd88e
    if (!player) return;
    EQPlayer* node = g_pEntityList;
    if (!node) return;
    short ownerID = (short)((EQPlayer*)player)->SpawnId;
    while (node) {
        if ((short)(node)->PetOwnerSpawnId == ownerID &&
            (char)(node)->Unknown15C == 0) {
            if ((int)((EQPlayer*)player)->ActorInfo != 0) {
                EQPMInfo* actor = ((EQPlayer*)player)->ActorInfo;
                actor->PetID = (short)(node)->SpawnId;
                return;
            }
        }
        node = node->Next;
    }
}
