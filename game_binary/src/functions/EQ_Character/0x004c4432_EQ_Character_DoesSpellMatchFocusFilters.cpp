#include "EQ_Spell.h"
extern int g_0x00606c64[]; // g_skillTypeTable -- an int[255] table {0xfe, 0...}; its elements [0x21] 0x00606ce8, [0x47] 0x00606d80, [0x4f] 0x00606da0 were spelled as their own ints (data H)
// 0x004c4432 EQ_Character_DoesSpellMatchFocusFilters
// Both spells are const EQ_Spell* and it returns bool, as MMOBUGS (EQClasses.cpp:4204) declares it; Mac and PPC give the same
// spells (ours: EQ_Spell*, char).
// member function (ECX=this), RET 8 cleans 2 stack args, switch over 11 focus-filter SPAs
#pragma optimize("gsy", on)


#include "EQ_Character.h"

// 0x004c4432

bool EQ_Character::DoesSpellMatchFocusFilters(const EQ_Spell* spellToCast, const EQ_Spell* focusSpell)
{
    if (g_0x00606c64[0x4f] == 0xfe) {      // 0x00606da0
        g_0x00606c64[0x4f] = 0;            // 0x00606da0
        g_0x00606c64[0] = 0x4f;
        g_0x00606c64[0x47] = 0x21;         // 0x00606d80
        g_0x00606c64[0x21] = 0x47;         // 0x00606ce8
    }

    bool matchesAllFilters = 1;
    int i = 1;

    while (matchesAllFilters == 1) {
        unsigned char attributeValue = focusSpell->Attrib[i];
        if (attributeValue == 0xfe || i >= 0xc)
            break;

        int matches;
        int focusVal;
        int compareValue;
        switch ((int)focusSpell->Attrib[i] - 0x86) {
        case 0:
            if ((short)(unsigned short)spellToCast->ClassLevel[Class] <= focusSpell->Base[i])
                break;
            matchesAllFilters = 0;
            break;
        case 8:
            if ((short)(unsigned short)spellToCast->ClassLevel[Class] >= focusSpell->Base[i])
                break;
            matchesAllFilters = 0;
            break;
        case 1:
            matches = ((unsigned short)spellToCast->Resist == (unsigned short)focusSpell->Base[i]);
            if (!matches) matchesAllFilters = 0;
            break;
        case 2: {
            short baseValue = focusSpell->Base[i];
            if (0 < baseValue) {
                if (spellToCast->TargetType != (unsigned short)baseValue) matchesAllFilters = 0;
                break;
            }
            compareValue = spellToCast->TargetType;
            focusVal = -(int)baseValue;
            goto cmp_eq;
        }
        case 3: {
            int focusVal = focusSpell->Base[i];
            char sign = 1;
            if (focusVal < 0) {
                sign = 0;
                focusVal = -focusVal;
            }
            int skillIndex;
            for (skillIndex = 0; skillIndex < 0xc; skillIndex++) {
                unsigned int sval = spellToCast->Attrib[skillIndex];
                if (sval == 0xfe) goto c3_nomatch;
                if (focusVal == (int)sval || focusVal == g_0x00606c64[sval]) goto c3_match;
            }
        c3_nomatch:
            if (sign) matchesAllFilters = 0;
            break;
        c3_match:
            if (!sign) matchesAllFilters = 0;
            break;
        }
        case 4:
            matches = ((unsigned short)spellToCast->SpellType == (unsigned short)focusSpell->Base[i]);
            if (!matches) matchesAllFilters = 0;
            break;
        case 5:
            if (focusSpell->Base[i] > 0) {
                focusVal = focusSpell->Base[i];
                if (spellToCast->ID != focusVal) matchesAllFilters = 0;
                break;
            }
            focusVal = focusSpell->Base[i];
            compareValue = -spellToCast->ID;
        cmp_eq:
            if (compareValue == focusVal) matchesAllFilters = 0;
            break;
        case 6: {
            short dur = CalculateSpellDuration((EQ_Spell*)spellToCast, Level, 0);   // 0x004ca746 still takes EQ_Spell* (a later pass's; Mac, PPC, MMOBUGS: const)
            if (dur >= focusSpell->Base[i]) break;
            matchesAllFilters = 0;
            break;
        }
        case 7:
            if ((unsigned int)spellToCast->DurationType <= 0) break;
            matchesAllFilters = 0;
            break;
        case 9:
            if ((unsigned int)spellToCast->CastTime < (unsigned int)(int)focusSpell->Base[i])
                matchesAllFilters = 0;
            break;
        case 0xa:
            if ((unsigned int)spellToCast->CastTime <= (unsigned int)(int)focusSpell->Base[i]) break;
            matchesAllFilters = 0;
            break;
        }
        i++;
    }

    return matchesAllFilters;
}
