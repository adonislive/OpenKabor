#include "CCursorAttachment.h"
#include "StringTable.h"   // the constants this file now names
#include "CCastSpellWnd.h"
#include "EQ_Spell.h"
#include "SpellManager.h"
#include "EQ_PC.h"

// 0x0043501f CSpellBookWnd_FinishScribing




#include "CEverQuest.h"


#pragma optimize("y", off)
#include "CSpellBookWnd.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
void CSpellBookWnd::FinishScribing(int slot, int spellId)   // 0x0043501f
{
    char buffer[512];

    g_pCharInfo->SpellBook[slot] = (short)spellId;

    EQ_Spell* spell;
    if (spellId >= 0 && spellId < 0xFA0) {
        spell = g_pSpellManager->Spells[spellId];
    } else {
        spell = g_pSpellManager->DefaultSpell;
    }

    build_token_string_PARAM((char*)(buffer), (int)(STR_YOU_HAVE_FINISHED_SCRIBING), spell->Name, 0, 0, 0, 0, 0, 0, 0, 0);
    g_pEverQuest->dsp_chat(buffer, 0x108, 1); // 0x00537f99
    UpdateSpellBookDisplay(); // 0x004352ff
    ((CCastSpellWnd*)g_pCursorAttachment)->Deactivate();
}
#pragma optimize("y", on)
