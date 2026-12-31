#include "CCursorAttachment.h"
#include "CSpellBookWnd.h"
#include "CButtonWnd.h"
#include "EQ_Spell.h"
#include "SpellManager.h"
#include "EQ_PC.h"
extern "C" int g_0x007d0254; // best guess: g_actionInProgress; C, decided for this address
// 0x004348f8 CSpellBookWnd_StartSpellMemorizationDrag

extern "C" bool IsValidSpellIndex(int);   // 0x004d79ea






#include "StringTable.h"


#include "CEverQuest.h"


#include "EQMisc.h"   // g_WaitingForServerAck
void CSpellBookWnd::StartSpellMemorizationDrag(int spellBookSlotIndex, CButtonWnd* pButton)   // 0x004348f8
{
    if (g_WaitingForServerAck != 0) return;
    if (!g_pCursorAttachment->IsOkToActivate(1)) return; // 0x00419444
    if (MemorizingSpellIndex != -1) return;
    if (ScribeIndex != -1) return;

    if (!IsValidSpellIndex(   // 0x004d79ea
        (int)(short)g_pCharInfo->SpellBook[spellBookSlotIndex])) return;

    short spellIdShort = g_pCharInfo->SpellBook[spellBookSlotIndex];
    short* mem = &g_pCharInfo->MemorizedSpell[0];
    for (int i = 0; i < 8; i++, mem++) {
        if (*mem == spellIdShort) {
            g_pEverQuest->dsp_chat( // 0x005380fd
                g_pStringTable->getString(STR_YOU_CANNOT_MEMORIZE_A_SPELL_YOU, 0)); // 0x007f9490; 0x00550efe
            return;
        }
    }

    int spellId = (int)spellIdShort;
    EQ_Spell* spell;
    if (spellId >= 0 && spellId < 0xfa0)
        spell = g_pSpellManager->Spells[spellId];
    else
        spell = g_pSpellManager->DefaultSpell;

    if (!spell) return;

    if ((int)(unsigned char)(char)g_pCharInfo->Level -
        (int)(unsigned char)(char)spell->ClassLevel[(unsigned char)(char)g_pCharInfo->Class] >= 0) {
        g_pCursorAttachment->Activate((CTextureAnimation*)((int)pButton->ButtonTemplate.NormalDecal), 1, spellBookSlotIndex, -1);   // 0x0063d640; 0x00418abb
        return;
    }

    g_pEverQuest->dsp_chat( // 0x005380fd
        g_pStringTable->getString(STR_YOU_ARE_NOT_HIGH_ENOUGH_LEVEL_TO_MEMORIZE, 0)); // 0x007f9490; 0x00550efe
}
