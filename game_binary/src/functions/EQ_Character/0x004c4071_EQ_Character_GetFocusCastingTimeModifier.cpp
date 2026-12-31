#include "EQ_Equipment.h"
#include "EQ_Spell.h"
#include "SpellManager.h"
// 0x004c4071 EQ_Character_GetFocusCastingTimeModifier - real C++
// Its parameters are (const EQ_Spell*, EQ_Equipment**), as Mac, PPC and MMOBUGS (EQClasses.cpp:4192) declare them (ours were
// EQ_Spell*, int). It returns const int, as MMOBUGS declares it (ours: int).

extern "C" {
bool __cdecl IsValidSpellIndex(int);   // 0x004d79ea
}

#include "EQ_Character.h"
// 0x004c4071

const int EQ_Character::GetFocusCastingTimeModifier(const EQ_Spell* spellData, EQ_Equipment** outItemPtr) {
    int result = 0;
    EQ_Equipment* focusItem = GetFocusItem(spellData, 0x7f);   // 0x004c41b5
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
                result = -((unsigned)(bonus * spellData->CastTime) / 100);
            }
        }
    }
    EQ_Spell* focusEffect = GetFocusEffect(spellData, 0x7f);
    if (focusEffect) {
        int bonus2 = focusEffect->Base[0];
        result -= (unsigned)(bonus2 * spellData->CastTime) / 100;
    }
    return result;
}
