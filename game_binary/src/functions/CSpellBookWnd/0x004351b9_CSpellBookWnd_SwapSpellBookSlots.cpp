#include "CSpellBookWnd.h"
#include "EQ_PC.h"

// 0x004351b9 CSpellBookWnd_SwapSpellBookSlots



#include "StringTable.h"


#include "CEverQuest.h"


void CSpellBookWnd::SwapSpellBookSlots(int slotA, int slotB)   // 0x004351b9
{
    if (slotA < 0)
        return;
    if (slotB < 0)
        return;

    int spellA = g_pCharInfo->SpellBook[slotA];

    g_pEverQuest->dsp_chat( // 0x00537f99
        g_pStringTable->getString(STR_SWAPPING_SPELL_BOOK_SCRIBE_SLOTS, 0), // 0x007f9490; 0x00550efe
        0xF, 1);

    g_pCharInfo->SpellBook[slotA] = g_pCharInfo->SpellBook[slotB];
    g_pCharInfo->SpellBook[slotB] = spellA;

    SelectedSpell |= -1;
    UpdateSpellBookDisplay(); // 0x004352ff
}
