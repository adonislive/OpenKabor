#include "EQ_Spell.h"
#include "SpellManager.h"
// 0x004c830b EQ_Character_IsStackBlocked


#include <stdlib.h>  // abs (the real C runtime header)

#include "EQ_Character.h"
// 0x004c830b

char EQ_Character::IsStackBlocked(EQ_Spell* newSpell)
{
    EQ_Spell* spellToCheck = newSpell;
    if (newSpell == 0 || SpawnInfo == 0)
        return 0;
    if (BardCastBard(newSpell, Class) != 0)
        return 0;
    int buffIndex = 0;
    while (buffIndex < (unsigned char)GetMaxBuffs()) {   // 0x004c4637
        _GAMEBUFFINFO* buffSlot = GetBuff(buffIndex);   // 0x004c465a
        int existingSpellId = buffSlot->SpellId;
        EQ_Spell* existingSpell;
        if (existingSpellId < 0 || existingSpellId >= 0xfa0)
            existingSpell = g_pSpellManager->DefaultSpell;
        else
            existingSpell = g_pSpellManager->Spells[existingSpellId];
        if (existingSpell != 0 &&
            (existingSpellId != spellToCheck->ID || spellToCheck->ID == 0xabf)) {
            for (int j = 0; j < 0xc; j++) {
                unsigned char attr = existingSpell->Attrib[j];
                if (attr == 0xfe)
                    break;
                if (attr != 0x94)
                    continue;
                int blockType = existingSpell->Base[j];
                int blockIdx = existingSpell->Calc[j];
                if (blockIdx > 0xc8)
                    blockIdx -= 0xc9;
                int existingValue = abs((int)existingSpell->Max[j]);  // 0x005c7180
                if ((unsigned char)spellToCheck->Attrib[blockIdx] != blockType)
                    continue;
                int newValue = spellToCheck->Base[blockIdx];
                if (spellToCheck->Max[blockIdx] != 0)
                    newValue = spellToCheck->Max[blockIdx];
                if (newValue > existingValue)
                    continue;
                for (int i = 0; i < 0x100; i++) {
                    if (spellToCheck->Attrib[i] == 0x94 &&
                        spellToCheck->Base[i] == blockType &&
                        ((unsigned char)spellToCheck->Calc[i] - 0xc9) == blockIdx)
                        newValue = spellToCheck->Max[i];
                }
                if (newValue <= existingValue)
                    return 1;
            }
        }
        buffIndex++;
    }
    return 0;
}
