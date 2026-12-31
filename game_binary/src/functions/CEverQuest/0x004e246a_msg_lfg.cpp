// 0x004e246a msg_lfg
// PPC names it, msg_lfg(LFGMsg2*); ours was msg_lfg_command (file CEverQuest_HandleWorldMessage_UpdateBazaarStatus2).
// Message 0x41F0 (LFGCommand); the same record as msg_trader 0x004e2415, as PPC has.

#include "CDisplay.h"
#include "Packets.h"   // idValue, message 0x41F0
#include "EQPlayer.h"
#include "EQPMInfo.h"

extern "C" void __cdecl msg_lfg(idValue* msg) {   // 0x004e246a; message 0x41F0
    unsigned short entityId = msg->spawn_id;
    int entity;
    if (entityId <= 0 || entityId >= 0x1388) {
        entity = 0;
    } else {
        entity = (int)g_EntityArray[(unsigned int)entityId];
    }
    if (!entity) return;
    EQPMInfo* actor = ((EQPlayer*)entity)->ActorInfo;
    if (!actor) return;
    actor->IsLookingForGroup = msg->value;
    g_pDisplay->UpdateNameSprite((EQPlayer*)(entity)); // 0x004b0b8c
}
