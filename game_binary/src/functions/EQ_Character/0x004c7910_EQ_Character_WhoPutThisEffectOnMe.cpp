#include "EQ_Spell.h"
#include "SpellManager.h"
// 0x004c7910 EQ_Character_WhoPutThisEffectOnMe
// TEST: tail-merge bait -- two explicit return GetBuffSourceID(i) statements
// instead of one shared `found:` label. Cost pass counts 2 i-refs (i=6 > attr=5
// -> i wins -4), tail-merge collapses both returns to one emitted block -> same bytes.

extern "C" bool IsValidSpellIndex(int);    // 0x004d79ea; IsValidSpellIndex (cdecl, returns bool/char)

#include "EQ_Character.h"
#include "EQPlayer.h"
// 0x004c7910

unsigned short EQ_Character::WhoPutThisEffectOnMe(char attributeType, int spellId)
{
    EQPlayer* p = SpawnInfo;
    if (p == 0)
        return 0;
    if ((int)(p)->ActorInfo == 0)
        return 0;

    int i;
    for (i = 0; (short)i < (short)((unsigned char)GetMaxBuffs()); i++) {   // 0x004c4637
        _GAMEBUFFINFO* buffSlot = GetBuff(i);   // 0x004c465a
        if (buffSlot->BuffType != 0) {
            short bs = buffSlot->SpellId;
            if (bs > 3999)
                bs = 3999;
            int currentSpellId = bs;
            if (IsValidSpellIndex(currentSpellId)) {   // 0x004d79ea
                EQ_Spell* spellData;
                if (currentSpellId < 0 || currentSpellId >= 4000)
                    spellData = g_pSpellManager->DefaultSpell;
                else
                    spellData = g_pSpellManager->Spells[currentSpellId];
                if (spellData != 0) {
                    char valid = IsValidSpellIndex(spellId);   // 0x004d79ea
                    if (valid && spellId == currentSpellId)
                        return (unsigned short)((unsigned int)GetBuffSourceID(i));
                    valid = IsValidSpellIndex(spellId);   // 0x004d79ea
                    if (!valid) {
                        unsigned char attributeIndex;
                        attributeIndex &= valid;
                        do {
                            unsigned char attr = spellData->Attrib[attributeIndex];
                            if (attr != 0xfe && attr == (unsigned char)attributeType) {
                                short r = CalcAffectChange(spellData, buffSlot->CasterLevel, attributeIndex, buffSlot);
                                if (r < 0 || attributeType == 0x16 || attributeType == 0x17 || attributeType == 0x39)
                                    return (unsigned short)((unsigned int)GetBuffSourceID(i));
                            }
                            attributeIndex++;
                        } while (attributeIndex < 0xc);
                    }
                }
            }
        }
    }
    return 0;
}
