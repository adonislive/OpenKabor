#include "CDisplay.h"
#include "StringTable.h"   // the constants this file now names
#include "EQ_Spell.h"
#include "SpellManager.h"
#include "EQ_PC.h"
#include "EQPlayer.h"

// 0x00434b38 CSpellBookWnd_FinishMemorizing







#include "CEverQuest.h"

#pragma optimize("y", off)
#include "CSpellBookWnd.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
#include "EQPMInfo.h"
void CSpellBookWnd::FinishMemorizing(int gemIndex, int spellId)   // 0x00434b38
{
    char buffer[512];

    g_pCharInfo->MemorizedSpell[gemIndex] = (short)spellId;

    EQ_Spell* spell;
    if (spellId >= 0 && spellId < 0xFA0)
        spell = g_pSpellManager->Spells[spellId];
    else
        spell = g_pSpellManager->DefaultSpell;

    build_token_string_PARAM((char*)(buffer), (int)(STR_YOU_HAVE_FINISHED_MEMORIZING), spell->Name, 0, 0, 0, 0, 0, 0, 0, 0);
    g_pEverQuest->dsp_chat(buffer, 0x108, 1); // 0x00537f99

    EQ_Spell* spell2;
    if (spellId >= 0 && spellId < 0xFA0)
        spell2 = g_pSpellManager->Spells[spellId];
    else
        spell2 = g_pSpellManager->DefaultSpell;

    int timeout = g_pDisplay->GameTimeMs + spell2->RecastTime + 0x3E8;
    g_pSelf->ActorInfo->RecastTimeout[gemIndex] = timeout;
}
#pragma optimize("y", on)
