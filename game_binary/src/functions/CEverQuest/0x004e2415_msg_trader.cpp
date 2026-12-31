#include "CBazaarSearchWnd.h"
#include "Packets.h"   // idValue, message 0x4218
// 0x004e2415 msg_trader
// PPC names it, msg_trader(LFGMsg2*); ours was msg_become_trader (file CEverQuest_HandleWorldMessage_UpdateEntityBazaarStatus).
// Message 0x4218 (BecomeTrader).

#include "CDisplay.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"

extern "C" void __cdecl msg_trader(idValue* msg) {   // 0x004e2415; message 0x4218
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
    actor->IsTrader = msg->value;
    g_pDisplay->UpdateNameSprite((EQPlayer*)(entity)); // 0x004b0b8c
    if (g_pBazaarSearchWnd)
        g_pBazaarSearchWnd->UpdatePlayerUpdateButton(1); // 0x0040556d
}
