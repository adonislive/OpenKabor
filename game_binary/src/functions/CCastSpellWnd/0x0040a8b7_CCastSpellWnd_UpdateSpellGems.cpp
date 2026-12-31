#include "EQ_Spell.h"
#include "SpellManager.h"
#include "CSpellGemWnd.h"
#include "CActionsWnd.h"
#include "CSpellBookWnd.h"
#include "CCastSpellWnd.h"
#include "EQ_PC.h"
// 0x0040a8b7 CCastSpellWnd_UpdateSpellGems
// computed spell offset (startIdx*2+0xb32) -> compiler synthesizes walked EDI IV = SIB base
extern "C" bool IsValidSpellIndex(int spellId);   // 0x004d79ea



// 0x0040a8b7
void CCastSpellWnd::UpdateSpellGems(int startIdx)   // 0x0040a8b7 (it walks this window's Spell[8], +0x13C)
{
    int count = 8;
    int i = 0;

    if ((int)g_pCharInfo == i)
        return;

    if (startIdx > -1) {
        i = startIdx;
        count = startIdx + 1;
    }
    startIdx = i;
    if (startIdx >= count)
        return;

    while (1) {
        if (Spell[startIdx] == 0)
            return;

        int gemTint = 0xff000000;
        int iconId = -1;

        int spellId = g_pCharInfo->MemorizedSpell[startIdx];

        if (IsValidSpellIndex(spellId)) {   // 0x004d79ea
            spellId = g_pCharInfo->MemorizedSpell[startIdx];

            EQ_Spell* spell;
            if (spellId >= 0 && spellId < 0xfa0)
                spell = g_pSpellManager->Spells[spellId];
            else
                spell = g_pSpellManager->DefaultSpell;

            unsigned int field96 = spell->TargetType;
            iconId = spell->Icon;

            switch (field96) {
            case 0: case 1: case 5: case 7: case 9:
            case 10: case 11: case 12: case 13: case 14:
            case 15: case 16: case 17: case 18: case 19:
            case 20: case 27:
                gemTint = 0xffde2121;
                break;
            case 6:
                gemTint = 0xffcede29;
                break;
            case 8: case 21: case 22: case 23: case 28: case 30:
                gemTint = ((unsigned)spell->AoeDuration < 0xbb8) ? 0xff42de63 : 0xffde7b21;
                break;
            case 2: case 4: case 24: case 25: case 26: case 29: case 31:
                gemTint = 0xff5242de;
                break;
            case 3: case 40: case 41:
                gemTint = 0xff9c31de;
                break;
            default:
                break;
            }
        }

        Spell[startIdx]->SetSpellIconIndex(iconId); // 0x005a5f60
        Spell[startIdx]->SetSpellGemTint(gemTint); // 0x005a5fa0
        UpdateSpellGemTooltips(startIdx); // 0x0040aa1d

        startIdx++;
        if (startIdx >= count)
            return;
    }
}
