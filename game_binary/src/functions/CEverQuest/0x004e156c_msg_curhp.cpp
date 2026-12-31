#include "EQ_PC.h"
#include "EQPlayer.h"
#include "Packets.h"   // SpawnHPUpdate_Struct, message 0x4183

// 0x004e156c msg_curhp
// PPC names it, msg_curhp(char*); ours was msg_spawn_hp_update (file CEverQuest_packed_handler_4e156c). Message 0x4183, a
// spawn's HP record; the other HP message, 0x40B2, is handled inside HandleWorldMessage 0x004e829f.
// ============================================================================
#include "EQ_Main.h"
extern "C" void __cdecl msg_curhp(SpawnHPUpdate_Struct* msg) {   // 0x004e156c; message 0x4183
    unsigned short entityId = msg->spawn_id;
    EQPlayer* entity;
    if (entityId <= 0 || entityId >= 0x1388) {
        entity = 0;
    } else {
        entity = g_EntityArray[(unsigned int)entityId];
    }
    if (!entity) return;
    entity->HpCurrent = msg->cur_hp;
    if (entity != g_pSelf) return;
    if (!g_pCharInfo) return;
    g_pCharInfo->CurHPWithoutItems = (unsigned short)msg->cur_hp;
    if (!g_pEQMain) return;
    g_pEQMain->NeedsRedraw = 1;
}
