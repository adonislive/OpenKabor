#include "EQ_Spell.h"
#include "SpellManager.h"
// 0x004c42cb EQ_Character_GetFocusEffect
// Its spell is const EQ_Spell*, as Mac, PPC and MMOBUGS (EQClasses.cpp:4201) declare it (ours was EQ_Spell*).
// __thiscall, RET 8, 2 stack params (targetSpell, focusAttributeType)
// Idioms from twin 0x004c830b EQ_Character_IsStackBlocked (same TU)

extern "C" bool IsValidSpellIndex(int spellIndex);   // 0x004d79ea; IsValidSpellIndex (__cdecl)



#include "EQ_Character.h"

#pragma optimize("a", on)
EQ_Spell* EQ_Character::GetFocusEffect(const EQ_Spell* targetSpell, int focusAttributeType)
{
    unsigned char cls;
    if (targetSpell == 0 || (cls = Class) == CLASS_BARD ||
        cls == CLASS_WARRIOR || cls == CLASS_ROGUE || cls == CLASS_MONK)
        return 0;

    EQ_Spell* bestPos = 0;
    EQ_Spell* bestNeg = 0;
    int bestPosBase = 0;
    int bestNegBase = 0;
    for (int buffSlotIndex = 0; buffSlotIndex <= (unsigned char)this->GetMaxBuffs(); buffSlotIndex++) {   // 0x004c4637
        _GAMEBUFFINFO buff = *this->GetBuff(buffSlotIndex);   // 0x004c465a; copied by value
        if ((char)buff.BuffType != 0) {
            int spellIndex = buff.SpellId;
            if (IsValidSpellIndex(spellIndex)) {   // 0x004d79ea
                EQ_Spell* cur;
                if (spellIndex < 0 || spellIndex >= 0xfa0)
                    cur = g_pSpellManager->DefaultSpell;
                else
                    cur = g_pSpellManager->Spells[spellIndex];
                if (cur != 0 && cur->Attrib[0] == (unsigned int)focusAttributeType &&
                    (cur->Base[0] < bestNegBase || cur->Base[0] > bestPosBase ||
                     bestPos == 0 || bestNeg == 0) &&
                    this->DoesSpellMatchFocusFilters(targetSpell, cur)) {
                    int cbv = cur->Base[0];
                    SpellManager* mgr = g_pSpellManager;
                    if (cbv < bestNegBase || bestNeg == 0) {
                        bestNegBase = cbv;
                        if (spellIndex < 0 || spellIndex >= 0xfa0)
                            bestNeg = mgr->DefaultSpell;
                        else
                            bestNeg = mgr->Spells[spellIndex];
                    }
                    if (cbv > bestPosBase || bestPos == 0) {
                        bestPosBase = cbv;
                        if (spellIndex < 0 || spellIndex >= 0xfa0)
                            bestPos = mgr->DefaultSpell;
                        else
                            bestPos = mgr->Spells[spellIndex];
                    }
                }
            }
        }
    }
    if (bestNegBase < 0)
        return bestNeg;
    return bestPos;
}
