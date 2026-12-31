#include "EQ_Spell.h"
#include "SpellManager.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
// 0x004f3cbb allowslashcommand

#include "EQ_Main.h"
extern "C" unsigned char g_0x008092d8;   // is_new_ui

extern "C" bool __cdecl IsValidSpellIndex(int spellIndex);   // 0x004d79ea; IsValidSpellIndex
extern "C" char __cdecl IsNoSlashWndActive();                 // 0x00545bbd; IsNoSlashWndActive

#include "EQ_Character.h"

#include "StringTable.h"

#include "CEverQuest.h"
#include "EQPMInfo.h"
#include "EQMisc.h"   // g_bNewUI

__forceinline int dsp_msg(int id)
{
    g_pEverQuest->dsp_chat((char*)((int)g_pStringTable->getString(id, 0)), 0x111, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
    return 0;
}

// 0x004f3cbb
int allowslashcommand()   // 0x004f3cbb (was g_0x004f3cbb, now the Mac / PPC name)
{
    int zero = 0;

    if (g_SafelockPassword[0] != 0)
        return dsp_msg(0x2f3f);

    if (g_pSelf != 0 && g_pSelf->StandingState == 0x66)
        return dsp_msg(0x3050);

    if (IsValidSpellIndex(g_pSelf->ActorInfo->CastingSpellId)) {   // 0x004d79ea
        int idx = g_pSelf->ActorInfo->CastingSpellId;
        EQ_Spell* spell;
        if (idx < 0 || idx >= 0xfa0)
            spell = g_pSpellManager->DefaultSpell;
        else
            spell = g_pSpellManager->Spells[idx];
        if (g_pCharInfo->BardCastBard(spell, g_pSelf->Class) == 0) // 0x004c61f1
            return dsp_msg(0x328a);
    }

    if (g_bNewUI != 0) {
        if (IsNoSlashWndActive() != 0)   // 0x00545bbd
            return dsp_msg(0x2f34);
    } else {
        EQ_Main* m = g_pEQMain;
        if (m != 0) {
            if (m->Active == 0
                || m->MerchantOpen != 0
                || m->LootOpen != 0
                || m->TradeOpen != 0
                || m->BankOpen != 0)
                return dsp_msg(0x2f34);
        }
    }
    return 1;
}
