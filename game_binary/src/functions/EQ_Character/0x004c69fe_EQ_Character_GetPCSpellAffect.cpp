#include "EQ_Spell.h"
#include "SpellManager.h"
// 0x004c69fe EQ_Character_GetPCSpellAffect

#include "EQ_Character.h"
// 0x004c69fe

_GAMEBUFFINFO* EQ_Character::GetPCSpellAffect(char effectType, short* outBuffSlot)
{
    EQ_Character* self = this;
    if (outBuffSlot != 0)
        *outBuffSlot = -1;

    if (effectType == '7') {
        int bestEffectValue = -1;
        _GAMEBUFFINFO* resultBuff = 0;
        for (int buffIndex = 0; (short)buffIndex < (short)((unsigned char)(self)->GetMaxBuffs()); buffIndex++) {   // 0x004c4637
            _GAMEBUFFINFO* currentBuff = (self)->GetBuff((short)buffIndex);   // 0x004c465a
            if (currentBuff->BuffType != 0) {
                int spellId = currentBuff->SpellId;
                EQ_Spell* spell;
                if (spellId < 0 || spellId >= 4000)
                    spell = g_pSpellManager->DefaultSpell;
                else
                    spell = g_pSpellManager->Spells[spellId];
                if (spell != 0) {
                    for (short effectSlot = 0; effectSlot < 0xc; effectSlot++) {
                        char attrib = spell->Attrib[effectSlot];
                        if (attrib == -2) break;
                        if (attrib == '7' &&
                            (bestEffectValue == -1 ||
                             (bestEffectValue >= 0 &&
                              spell->Base[effectSlot] > bestEffectValue))) {
                            if (outBuffSlot != 0)
                                *outBuffSlot = (short)buffIndex;
                            bestEffectValue = spell->Base[effectSlot];
                            resultBuff = currentBuff;
                        }
                    }
                }
            }
        }
        return resultBuff;
    }
    else {
        for (int i = 0; (short)i < (short)((unsigned char)(self)->GetMaxBuffs()); i++) {   // 0x004c4637
            _GAMEBUFFINFO* currentBuff = (self)->GetBuff((short)i);   // 0x004c465a
            if (currentBuff->BuffType != 0) {
                int spellId = currentBuff->SpellId;
                EQ_Spell* spell;
                if (spellId < 0 || spellId >= 4000)
                    spell = g_pSpellManager->DefaultSpell;
                else
                    spell = g_pSpellManager->Spells[spellId];
                if (spell != 0) {
                    for (short slot = 0; slot < 0xc; slot++) {
                        char attrib = spell->Attrib[slot];
                        if (attrib == -2) break;
                        if (attrib == effectType) {
                            if (outBuffSlot != 0)
                                *outBuffSlot = (short)i;
                            return currentBuff;
                        }
                    }
                }
            }
        }
        return 0;
    }
}
