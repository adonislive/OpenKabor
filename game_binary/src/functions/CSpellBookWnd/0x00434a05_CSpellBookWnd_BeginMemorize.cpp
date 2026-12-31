#include "CSpellBookWnd.h"
#include "EQ_Spell.h"
#include "SpellManager.h"
#include "EQ_PC.h"
extern "C" int g_0x007d0254; // best guess: g_actionInProgress; C, decided for this address
// 0x00434a05 CSpellBookWnd_BeginMemorize
// Zeal's name at this address (game_ui.h:1203-1205, BeginMemorize(int book_index, int gem_index, bool unsure)), which
// ranks first. MMOBUGS's eqgame.h:574 (CSpellBookWnd__StartSpellMemorization, at this address), Mac and PPC
// (StartSpellMemorization(int, int, bool)) and MMOBUGS's list (EQClasses.h:4141, EQClasses.cpp:2702) call it
// StartSpellMemorization. It starts memorizing a book spell into a gem. Caller: CCastSpellWnd::HandleSpellLeftClick 0x0040a4f5.

extern "C" bool __cdecl IsValidSpellIndex(int);  // 0x004d79ea; IsValidSpellIndex




#include "StringTable.h"


#include "CEverQuest.h"



#pragma optimize("y", off)
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
bool CSpellBookWnd::BeginMemorize(int spellBookSlot, int gemSlot, bool isReplace)   // 0x00434a05
{
    int zero = 0;
    char buffer[512];
    EQ_PC* charInfo;
    short newSpell;
    EQ_Spell* spell;
    int sid;
    int i;
    short* memPtr;

    if (g_WaitingForServerAck == zero && MemorizingSpellIndex == -1 && ScribeIndex == -1) {
        if (isReplace != 0) {
            charInfo = g_pCharInfo;
            if (charInfo->MemorizedSpell[gemSlot] != charInfo->SpellBook[spellBookSlot])
                goto memorize;
        }
        else {
            if (IsValidSpellIndex((int)(short)g_pCharInfo->MemorizedSpell[gemSlot]))   // 0x004d79ea
                goto done;
            charInfo = g_pCharInfo;
            goto memorize;
        }
    }
done:
    return 0;

memorize:
    i = 0;
    newSpell = charInfo->SpellBook[spellBookSlot];
    memPtr = charInfo->MemorizedSpell;
    for (; i < 8; ++i, ++memPtr) {
        if (*memPtr == newSpell) {
            g_pEverQuest->dsp_chat( // 0x005380fd
                g_pStringTable->getString(STR_YOU_CANNOT_MEMORIZE_A_SPELL_YOU, (bool*)(zero))); // 0x007f9490; 0x00550efe
            return 0;
        }
    }

    sid = (int)newSpell;
    if (sid < zero || sid >= 0xfa0)
        goto out_of_range;
    spell = g_pSpellManager->Spells[sid];
    goto have_spell;

out_of_range:
    spell = g_pSpellManager->DefaultSpell;

have_spell:
    build_token_string_PARAM((char*)(buffer), (int)(STR_BEGINNING_TO_MEMORIZE), spell->Name, (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
    g_pEverQuest->dsp_chat(buffer, 0x108, 1); // 0x00537f99

    MemorizingSpellIndex = gemSlot;
    MemorizingSpellId = (int)(short)g_pCharInfo->SpellBook[spellBookSlot];
    MemTicksLeft = 0x5c;
    return 1;
}
#pragma optimize("y", on)
