#include "CCursorAttachment.h"
#include "CSpellBookWnd.h"
#include "CCastSpellWnd.h"

// 0x00435531 CSpellBookWnd_StopSpellBookAction



#include "StringTable.h"


#include "CEverQuest.h"


void CSpellBookWnd::StopSpellBookAction()   // 0x00435531
{
    SelectedSpell |= -1;

    CCastSpellWnd* castWnd = (CCastSpellWnd*)g_pCursorAttachment;
    if (castWnd->LastUpdate == 1) {
        castWnd->Deactivate();
    }

    if (MemorizingSpellIndex != -1) {
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_ABORTING_MEMORIZATION_OF_SPELL, 0), // 0x007f9490; 0x00550efe
            0x108, 1);
        MemorizingSpellIndex |= -1;
        return;
    }

    if (ScribeIndex != -1) {
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_ABORTED_SCRIBING_SPELL, 0), // 0x007f9490; 0x00550efe
            0x108, 1);
        ScribeIndex |= -1;
    }
}
