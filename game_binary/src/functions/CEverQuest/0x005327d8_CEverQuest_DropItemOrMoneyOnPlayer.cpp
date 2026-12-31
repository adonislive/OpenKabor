#include "CTradeWnd.h"
#include "StringTable.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
#include "EQ_Item.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
// 0x005327d8 CEverQuest::DropItemOrMoneyOnPlayer
#include "EQMisc.h"
extern "C" void send_message(int, int, void*, int, int); // 0x0054e51a

extern "C" char CEverQuest_IsOkToTransact();   // the definer's declaration (_CEverQuest_IsOkToTransact, 0x0054825c CEverQuest_IsOkToTransact, a C name)
#include "CEverQuest.h"
#pragma optimize("y", off)
#include "CDisplay.h"
#include "EQPMInfo.h"
#include "Packets.h"   // TradeRequest_Struct, message 0x40D1 out
void CEverQuest::DropItemOrMoneyOnPlayer(EQPlayer* entity)   // 0x005327d8
{
    char type = (char)entity->Type;
    if (type != 0 && type != 1) return;
    EQPMInfo* actor = entity->ActorInfo;
    if (!actor) return;
    if ((int)(actor)->Rider != 0) return;
    CTradeWnd* tw = g_pTradeWnd;
    if (tw->Activated) {
        EQPlayer* tradeTarget = g_pTradeTarget;
        if (!tradeTarget) return;
        if ((int)entity != (int)tradeTarget) return;
        if (g_pCharInfo->Inventory[0] != 0) {
            tw->DropItemIntoTrade(); // 0x00439d48
            return;
        }
        tw->DropMoneyIntoTrade(); // 0x00439e9a
        return;
    }
    short selfSpawn = (short)g_pSelf->SpawnId;
    if (selfSpawn == (short)entity->SpawnId) return;
    union { char (__cdecl* f)(); char (CEverQuest::*m)(); } u;   // 0x0054825c: the definer's C function, called with this in ECX as before (the reverse union)
    u.f = &CEverQuest_IsOkToTransact;   // 0x0054825c
    if (!(this->*u.m)()) return;
    if (g_pDisplay->PlayerDistance(entity, g_pSelf, 1.0) // 0x004b1f80
        > entity->ModelHeightOffset + 20.0f) {   // 0x005e3840
        char buf[512];
        build_token_string_PARAM(buf, (int)(STR_YOU_ARE_TOO_FAR_AWAY_FROM_TO), (char*)((int)(stripName(entity->Name))), 0, 0, 0, 0, 0, 0, 0, 0);
        g_pEverQuest->dsp_chat(buf); // 0x005380fd
        goto _end;
    }
    if (entity->Type == 0) {
        EQ_Item* heldItem = g_pCharInfo->Inventory[0];
        if (heldItem) {
            if (!CanDrop(heldItem, (int)(1))) return;
        }
    }
    {
    TradeRequest_Struct pkt;   // message 0x40D1: give the held item or coins to this player
    pkt.to_id = (short)entity->SpawnId;
    pkt.from_id = (short)g_pSelf->SpawnId;
    send_message((int)&g_world, OP_TradeRequest, &pkt, sizeof(pkt), 1);   // 0x0054e51a
    }
_end:;
}
#pragma optimize("y", on)
