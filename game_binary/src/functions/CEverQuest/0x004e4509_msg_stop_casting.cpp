#include "CDisplay.h"
#include "EQPlayer.h"
#include "EQ_PC.h"

// 0x004e4509 msg_stop_casting
// PPC names it, msg_stop_casting(const stopcastingmsg*, int), in its slot between msg_guild_added 0x004e45ab and
// msg_altexpup 0x004e44a0; Mac's table gives stopcastingmsg {short cur_mana; short spell_nbr;}, our hpManaPair. Ours was
// msg_mana_change, the message's name (0x417F, ManaChange); PPC's says what it does: it sets Mana, then ends the cast
// (the gem's recast and fizzle times, StopSpellCast 0x004cb510 or StopSpellCast2 0x004cb4e8).
// ============================================================================
#include "EQ_Main.h"

#include "EQ_Character.h"
#include "EQPMInfo.h"
#include "Packets.h"   // hpManaPair, message 0x417F

extern "C" void __cdecl msg_stop_casting(const hpManaPair* msg, int type) {   // 0x004e4509; message 0x417F; type is its length
    if (!g_pCharInfo) return;

    g_pCharInfo->Mana = msg->mana;

    unsigned char idx = g_pSelf->ActorInfo->CastingSpellGemNumber;
    if (idx < 8) {
        g_pSelf->ActorInfo->RecastTimeout[idx] = g_pDisplay->GameTimeMs;
        g_pSelf->ActorInfo->FizzleTimeout = g_pDisplay->GameTimeMs;
    }

    if (type == 4) {
        g_pCharInfo->StopSpellCast(3, msg->color); // 0x004cb510
    } else {
        g_pCharInfo->StopSpellCast2(3); // 0x004cb4e8
    }

    if (g_pEQMain) {
        g_pEQMain->NeedsRedraw = 1;
    }
}
