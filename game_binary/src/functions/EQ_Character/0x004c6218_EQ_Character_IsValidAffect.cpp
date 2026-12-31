#include "EQ_Spell.h"
#include "SpellManager.h"

// 0x004c6218 EQ_Character_IsValidAffect
extern "C" bool __cdecl IsValidSpellIndex(int);   // 0x004d79ea
#include "EQ_Character.h"
// 0x004c6218
char EQ_Character::IsValidAffect(int buffSlotIdx) {
    if(buffSlotIdx >= 0) {
        if(buffSlotIdx < (unsigned char)GetMaxBuffs()) {   // 0x004c4637
            if(GetBuff(buffSlotIdx)->BuffType) {   // 0x004c465a
                int spellId = GetBuff(buffSlotIdx)->SpellId;   // 0x004c465a
                if(IsValidSpellIndex(spellId)) {   // 0x004d79ea
                    spellId = GetBuff(buffSlotIdx)->SpellId;   // 0x004c465a
                    EQ_Spell* spell;
                    if(spellId >= 0 && spellId < 4000)
                        spell = g_pSpellManager->Spells[spellId];
                    else
                        spell = g_pSpellManager->DefaultSpell;
                    if(spell) return 1;
                }
            }
        }
    }
    return 0;
}
