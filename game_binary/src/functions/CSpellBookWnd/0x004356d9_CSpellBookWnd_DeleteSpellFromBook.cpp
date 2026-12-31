#include "CSpellBookWnd.h"
#include "EQ_PC.h"

// 0x004356d9 CSpellBookWnd_DeleteSpellFromBook



#include "StringTable.h"


#include "CEverQuest.h"


void CSpellBookWnd::DeleteSpellFromBook(int slot, int succeeded)   // 0x004356d9
{
    if (succeeded == 1) {
        if (slot >= 0 && slot < 0x100) {
            g_pCharInfo->SpellBook[slot] |= -1;
            UpdateSpellBookDisplay(); // 0x004352ff

            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_THE_SPELL_HAS_BEEN_REMOVED_FROM, 0), // 0x007f9490; 0x00550efe
                0xF, 1);

            SelectedSpell |= -1;
            UpdateSpellBookDisplay(); // 0x004352ff
        }
    } else {
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_THAT_SPELL_COULD_NOT_BE_REMOVED, 0), // 0x007f9490; 0x00550efe
            0xF, 1);
    }
}
