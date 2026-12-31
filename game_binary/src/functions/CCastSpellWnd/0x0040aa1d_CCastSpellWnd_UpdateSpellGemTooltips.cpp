#include "CXWnd.h"
#include "EQ_Spell.h"
#include "SpellManager.h"
#include "EQ_PC.h"
#include <stdio.h>  // sprintf (the real C runtime header)
#include "CSpellBookWnd.h"
#include "CCastSpellWnd.h"
#include "CSpellGemWnd.h"
// 0x0040aa1d CCastSpellWnd_UpdateSpellGemTooltips

extern "C" bool IsValidSpellIndex(int spellId);  // 0x004d79ea; IsValidSpellIndex

#include "CXStr.h"
extern "C" char g_0x0062ffe0[];   // 0x0062ffe0



// 0x0040aa1d
void CCastSpellWnd::UpdateSpellGemTooltips(int gemIndex)   // 0x0040aa1d (this window's Spell[8])
{
    char tooltipText[512];
    int maxGemIndex = 8;
    int i = 0;
    if ((int)g_pCharInfo == i)
        return;

    if (gemIndex > -1) {
        i = gemIndex;
        maxGemIndex = gemIndex + 1;
    }
    gemIndex = i;
    if (gemIndex >= maxGemIndex)
        return;

    while (1) {
        if (Spell[gemIndex] == 0)
            return;

        if (IsValidSpellIndex((int)g_pCharInfo->MemorizedSpell[gemIndex])) {   // 0x004d79ea
            int spellId = (int)g_pCharInfo->MemorizedSpell[gemIndex];
            EQ_Spell* spell;
            if (spellId < 0 || spellId >= 0xfa0)
                spell = g_pSpellManager->DefaultSpell;
            else
                spell = g_pSpellManager->Spells[spellId];
            if (spell != 0) {
                sprintf(tooltipText, "%d) %s", gemIndex + 1, spell->Name);  // 0x005c5f6c; 0x005fc290
                ((CXWnd*)Spell[gemIndex])->SetTooltip(tooltipText);
            }
        } else {
            ((CXWnd*)Spell[gemIndex])->SetTooltip(g_0x0062ffe0);   // 0x0062ffe0
        }
        gemIndex++;
        if (gemIndex >= maxGemIndex)
            return;
    }
}
