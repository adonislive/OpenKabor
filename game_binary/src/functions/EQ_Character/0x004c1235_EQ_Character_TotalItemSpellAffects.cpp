#include "EQ_Equipment.h"
#include "EQ_Spell.h"
#include "SpellManager.h"
// 0x004c1235 EQ_Character_TotalItemSpellAffects
// Zeal names it at the address (total_item_spell_affects(int category)), here in the class's spelling; MMOBUGS's list
// (EQClasses.cpp:4147) and PPC (ItemSpellAffects__12EQ_CharacterFi) call it ItemSpellAffects. Ours was CalculateSpellEffectModifier.
// It pairs with TotalSpellAffects 0x004c6b6d (Zeal's total_spell_affects). It takes int, as Zeal, MMOBUGS and PPC declare it
// (ours took unsigned int).
// int __thiscall (EQ_Character* this, unsigned int effectType)  RET 4

extern "C" bool IsValidSpellIndex(int spellId);   // 0x004d79ea; IsValidSpellIndex (cdecl)

#include "EQ_Character.h"
// 0x004c1235

int EQ_Character::TotalItemSpellAffects(int effectType)
{
    int totalModifier = 0;
    EQ_Item** skillPtr = &Inventory[1];
    int remainingSlots = 0x15;
    do {
        EQ_Equipment* skillData = (EQ_Equipment*)*skillPtr;
        if (skillData != 0 && skillData->Type == 0) {
            int spellId = skillData->SpellIdEx;
            if (skillData->EffectBuffType >= 2 && (char)skillData->EffectTypeEx == 2) {
                if (IsValidSpellIndex(spellId)) {   // 0x004d79ea
                    EQ_Spell* spellData;
                    if (spellId < 0 || spellId >= 4000)
                        spellData = g_pSpellManager->DefaultSpell;
                    else
                        spellData = g_pSpellManager->Spells[spellId];
                    if (spellData != 0 && spellData->DurationType != 0) {
                        unsigned char effectIndex = 0;
                        do {
                            if (spellData->Attrib[effectIndex] != 0xfe && spellData->Attrib[effectIndex] == effectType) {
                                short v = CalcAffectChange(spellData, skillData->CastingLevelEx, effectIndex, (_GAMEBUFFINFO*)&skillData->EffectBuffType);   // the item's 10-byte buff record, laid out like _GAMEBUFFINFO (EQ_Equipment.h)
                                totalModifier += v;
                            }
                            effectIndex++;
                        } while (effectIndex < 0xc);
                    }
                }
            }
        }
        skillPtr++;
        remainingSlots--;
    } while (remainingSlots != 0);
    return totalModifier;
}
