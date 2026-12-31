#include "CSpellBookWnd.h"
#include "StringTable.h"   // the constants this file now names
#include "EQ_Spell.h"
#include "SpellManager.h"
#include "EQ_PC.h"
// 0x0040a662 CCastSpellWnd_ForgetMemorizedSpell
// Mac (__ZN13CCastSpellWnd20ForgetMemorizedSpellEi) and PPC (ForgetMemorizedSpell__13CCastSpellWndFi). Zeal's
// CastSpellWnd member at this address is Forget(int index) (game_ui.h:1282-1283); ours stays, as Forget does not say
// what it forgets (the hint-name rule).

extern "C" bool __cdecl IsValidSpellIndex(int spellId);  // 0x004d79ea; IsValidSpellIndex

#include "EQ_Character.h"
#include "CEverQuest.h"


#pragma optimize("y", on)
#include "CCastSpellWnd.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
void CCastSpellWnd::ForgetMemorizedSpell(int spellGemIndex)   // 0x0040a662
{
    int zero = 0;
    char chatMessage[512];
    int sid = (int)g_pCharInfo->MemorizedSpell[spellGemIndex];
    if (IsValidSpellIndex(sid)) {   // 0x004d79ea
        int sid2 = (int)g_pCharInfo->MemorizedSpell[spellGemIndex];
        EQ_Spell* spellData;
        if (sid2 >= 0 && sid2 < 4000)
            spellData = g_pSpellManager->Spells[sid2];
        else
            spellData = g_pSpellManager->DefaultSpell;
        if ((int)spellData->Name != zero) {
            EQ_Spell* spellData2;
            if (sid2 >= 0 && sid2 < 4000)
                spellData2 = g_pSpellManager->Spells[sid2];
            else
                spellData2 = g_pSpellManager->DefaultSpell;
            build_token_string_PARAM((char*)(chatMessage), (int)(STR_YOU_FORGET), spellData2->Name, (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
            g_pEverQuest->dsp_chat(chatMessage, 0x108, 1); // 0x00537f99
        }
        g_pCharInfo->MemorizedSpell[spellGemIndex] = (short)0xffff;
        if (IsBardSongPlaying()) {   // 0x0040a74a
            g_pCharInfo->StopSpellCast2(zero); // 0x004cb4e8
        }
    }
    UpdateSpellGems(spellGemIndex);
}
#pragma optimize("y", off)
