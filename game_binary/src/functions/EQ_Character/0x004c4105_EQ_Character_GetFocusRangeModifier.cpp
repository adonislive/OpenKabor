#include "EQ_Equipment.h"
#include "EQ_Spell.h"
#include "SpellManager.h"
// 0x004c4105 EQ_Character_GetFocusRangeModifier - real C++
// Its parameters are (const EQ_Spell*, EQ_Equipment**), as Mac, PPC and MMOBUGS (EQClasses.cpp:4195) declare them (ours were
// EQ_Spell*, int). It returns const int, as MMOBUGS declares it (ours: int).

extern "C" {
bool __cdecl IsValidSpellIndex(int);   // 0x004d79ea
    // g_0x005e6200: read as 0.01f (data placement: the literal sits at 0x005e6200)
}

#include "EQ_Character.h"

#pragma optimize("y", off)
// 0x004c4105
const int EQ_Character::GetFocusRangeModifier(const EQ_Spell* spellData, EQ_Equipment** outItemPtr) {
    int result = 0;
    int focusType = 0x81;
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
                result = (int)((float)bonus * spellData->Range * (0.01f));
            }
        }
    }
    EQ_Spell* focusEffect = GetFocusEffect(spellData, focusType);
    if (focusEffect) {
        int bonus2 = focusEffect->Base[0];
        result += (int)((float)bonus2 * spellData->Range * (0.01f));
    }
    return result;
}
#pragma optimize("y", on)
