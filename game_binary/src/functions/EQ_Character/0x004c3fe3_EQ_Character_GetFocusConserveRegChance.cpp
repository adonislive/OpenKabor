#include "EQ_Equipment.h"
#include "EQ_Spell.h"
#include "SpellManager.h"
// 0x004c3fe3 EQ_Character_GetFocusConserveRegChance
// MMOBUGS's list (EQClasses.cpp:4189, right before GetFocusCastingTimeModifier 0x004c4071, as here), Mac
// (__ZN12EQ_Character25GetFocusConserveRegChanceEPK8EQ_SpellPP12EQ_Equipment) and PPC name it; ours was GetSpellFocusChanceBonus.
// It looks up the focus item of type 0x83 for the spell and hands it back through the second argument, as its two neighbours
// do. Caller: CastingRequirementsMet 0x004c5a5d. Its parameters are (const EQ_Spell*, EQ_Equipment**), as Mac, PPC and MMOBUGS
// declare them (ours were EQ_Spell*, int). It returns const int, as MMOBUGS declares it (ours: int).

extern "C" {
bool __cdecl IsValidSpellIndex(int);   // 0x004d79ea
}

#include "EQ_Character.h"

#pragma optimize("y", off)
// 0x004c3fe3
const int EQ_Character::GetFocusConserveRegChance(const EQ_Spell* spellData, EQ_Equipment** outItemPtr) {
    int result = 0;
    int focusType = 0x83;
    EQ_Equipment* focusItem = GetFocusItem(spellData, focusType);   // 0x004c41b5
    if (focusItem) {
        if (outItemPtr)
            *outItemPtr = focusItem;
        int effectId = focusItem->FocusSpellId;
        if (IsValidSpellIndex(effectId)) {   // 0x004d79ea
            EQ_Spell* spell;
            if (effectId >= 0 && effectId < 0xfa0)
                spell = g_pSpellManager->Spells[effectId];
            else
                spell = g_pSpellManager->DefaultSpell;
            if (spell) {
                int bonus = spell->Base[0];
                if (bonus > 0)
                    result = bonus;
            }
        }
    }
    EQ_Spell* focusEffect = GetFocusEffect(spellData, focusType);
    if (focusEffect) {
        int bonus2 = focusEffect->Base[0];
        if (bonus2 > 0)
            result += bonus2;
    }
    return result;
}
#pragma optimize("y", on)
