// 0x004bce1d EQ_Character_InitSkills
// MMOBUGS's list (EQClasses.cpp:4063, InitSkills(unsigned char, unsigned int)), Mac (__ZN12EQ_Character10InitSkillsEht) and
// PPC (InitSkills__12EQ_CharacterFUcUs) name it; ours was InitializeCharacterSkills. It sets all 100 skills to 0xFF, opens the
// common ones, then the class's.
// thiscall, RET 8 (classId + 1 unused stack param)
// rep stosd fill (0x00ff00ff x 0x32) -> common zero block -> switch(classId) -> SkillDict loop
// Scheduler disabled under /O1: source store order == asm order.

// ZV(o): a pinned 0-store at byte offset o -- the calls name it as Skills[k] (EQ_OFFSET(EQ_Character, Skills) + k * 2); the pin stays, the bytes need it
#define ZV(o) (*(volatile unsigned short *)((char *)this + (o)) = 0)

#include "SkillManager.h"

#include "EQ_Character.h"

void EQ_Character::InitSkills(unsigned char classId, int unused)
{
    short *sb = Skills;
    short *fillp = sb;
    for (int rem = 100; rem != 0; rem--)
        *fillp++ = 0xff;

    Skills[SKILL_DODGE] = 0; Skills[SKILL_OFFENSE] = 0; Skills[SKILL_BIND_WOUND] = 0; Skills[SKILL_SWIMMING] = 0; Skills[SKILL_SENSE_HEADING] = 0; Skills[SKILL_HAND_TO_HAND] = 0; Skills[SKILL_DEFENSE] = 0;
    Skills[SKILL_BAKING] = 0; Skills[SKILL_FISHING] = 0; Skills[SKILL_BLACKSMITHING] = 0; Skills[SKILL_TAILORING] = 0; Skills[SKILL_BREWING] = 0; Skills[SKILL_FLETCHING] = 0; Skills[SKILL_BEGGING] = 0;
    Skills[SKILL_ALCOHOL_TOLERANCE] = 0; Skills[SKILL_POTTERY] = 0; Skills[SKILL_JEWELRY_MAKING] = 0;

    switch (classId) {
    case CLASS_WARRIOR:
        *sb = 0;
        Skills[SKILL_1H_SLASHING] = 0; Skills[SKILL_2H_BLUNT] = 0; Skills[SKILL_2H_SLASHING] = 0; Skills[SKILL_ARCHERY] = 0; Skills[SKILL_BASH] = 0; Skills[SKILL_DISARM] = 0; Skills[SKILL_DOUBLE_ATTACK] = 0;
        Skills[SKILL_DUAL_WIELD] = 0; Skills[SKILL_KICK] = 0; Skills[SKILL_PARRY] = 0; Skills[SKILL_PIERCING] = 0; Skills[SKILL_RIPOSTE] = 0; Skills[SKILL_THROWING] = 0;
        goto L109;
    case CLASS_CLERIC:
        *sb = 0;
        Skills[SKILL_2H_BLUNT] = 0; Skills[SKILL_ABJURATION] = 0; Skills[SKILL_ALTERATION] = 0; Skills[SKILL_CHANNELING] = 0; Skills[SKILL_CONJURATION] = 0; Skills[SKILL_DIVINATION] = 0; Skills[SKILL_EVOCATION] = 0;
        Skills[SKILL_MEDITATE] = 0;
        goto L165;
    case CLASS_PALADIN:
        *sb = 0;
        Skills[SKILL_1H_SLASHING] = 0; Skills[SKILL_2H_BLUNT] = 0; Skills[SKILL_PIERCING] = 0; Skills[SKILL_2H_SLASHING] = 0; Skills[SKILL_ABJURATION] = 0; Skills[SKILL_ALTERATION] = 0; Skills[SKILL_ARCHERY] = 0;
        Skills[SKILL_BASH] = 0; Skills[SKILL_CONJURATION] = 0; Skills[SKILL_DISARM] = 0; Skills[SKILL_DIVINATION] = 0; Skills[SKILL_DOUBLE_ATTACK] = 0; Skills[SKILL_EVOCATION] = 0; Skills[SKILL_MEDITATE] = 0;
        Skills[SKILL_PARRY] = 0; Skills[SKILL_CHANNELING] = 0;
        Skills[SKILL_RIPOSTE] = 0;
        goto L109;
    case CLASS_SHADOWKNIGHT:
        *sb = 0;
        Skills[SKILL_1H_SLASHING] = 0; Skills[SKILL_CHANNELING] = 0; Skills[SKILL_2H_BLUNT] = 0; Skills[SKILL_2H_SLASHING] = 0; Skills[SKILL_ABJURATION] = 0; Skills[SKILL_ALTERATION] = 0; Skills[SKILL_ARCHERY] = 0;
        Skills[SKILL_BASH] = 0; Skills[SKILL_CONJURATION] = 0; Skills[SKILL_DISARM] = 0; Skills[SKILL_DIVINATION] = 0; Skills[SKILL_DOUBLE_ATTACK] = 0; Skills[SKILL_EVOCATION] = 0; Skills[SKILL_MEDITATE] = 0;
        Skills[SKILL_PARRY] = 0; Skills[SKILL_HIDE] = 0; Skills[SKILL_PIERCING] = 0;
        Skills[SKILL_RIPOSTE] = 0;
        goto L109;
    case CLASS_RANGER:
        *sb = 0;
        Skills[SKILL_1H_SLASHING] = 0; Skills[SKILL_2H_BLUNT] = 0; Skills[SKILL_2H_SLASHING] = 0; Skills[SKILL_ABJURATION] = 0; Skills[SKILL_ALTERATION] = 0; Skills[SKILL_ARCHERY] = 0; Skills[SKILL_CONJURATION] = 0;
        Skills[SKILL_DISARM] = 0; Skills[SKILL_DIVINATION] = 0; Skills[SKILL_DOUBLE_ATTACK] = 0; Skills[SKILL_DUAL_WIELD] = 0; Skills[SKILL_CHANNELING] = 0; Skills[SKILL_EVOCATION] = 0; Skills[SKILL_KICK] = 0;
        Skills[SKILL_MEDITATE] = 0; Skills[SKILL_PARRY] = 0; Skills[SKILL_PIERCING] = 0; Skills[SKILL_RIPOSTE] = 0; Skills[SKILL_FORAGE] = 0; Skills[SKILL_HIDE] = 0; Skills[SKILL_SNEAK] = 0;
        Skills[SKILL_THROWING] = 0; Skills[SKILL_TRACKING] = 0;
    L109:
        Skills[SKILL_TAUNT] = 0;
        break;
    case CLASS_DRUID:
        *sb = 0;
        Skills[SKILL_1H_SLASHING] = 0; Skills[SKILL_2H_BLUNT] = 0; Skills[SKILL_ABJURATION] = 0; Skills[SKILL_ALTERATION] = 0; Skills[SKILL_CHANNELING] = 0; Skills[SKILL_CONJURATION] = 0; Skills[SKILL_DIVINATION] = 0;
        Skills[SKILL_EVOCATION] = 0; Skills[SKILL_FORAGE] = 0; Skills[SKILL_MEDITATE] = 0; Skills[SKILL_TRACKING] = 0;
    L165:
        Skills[SKILL_SPECIALIZE_ABJURE] = 0; Skills[SKILL_SPECIALIZE_ALTERATION] = 0; Skills[SKILL_SPECIALIZE_CONJURATION] = 0; Skills[SKILL_SPECIALIZE_DIVINATION] = 0; Skills[SKILL_SPECIALIZE_EVOCATION] = 0;
        break;
    case CLASS_MONK:
        *sb = 0;
        ZV(EQ_OFFSET(EQ_Character, Skills) + 2 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 16 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 20 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 30 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 37 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 51 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 11 * 2);
        ZV(EQ_OFFSET(EQ_Character, Skills) + 21 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 23 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 25 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 71 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 26 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 32 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 38 * 2);
        ZV(EQ_OFFSET(EQ_Character, Skills) + 39 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 42 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 52 * 2);
        Skills[SKILL_DUAL_WIELD] = 5;
        break;
    case CLASS_BARD:
        *sb = 0;
        ZV(EQ_OFFSET(EQ_Character, Skills) + 1 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 36 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 51 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 22 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 34 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 12 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 17 * 2);
        ZV(EQ_OFFSET(EQ_Character, Skills) + 27 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 29 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 71 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 35 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 39 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 41 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 42 * 2);
        ZV(EQ_OFFSET(EQ_Character, Skills) + 49 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 53 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 54 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 70 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 62 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 37 * 2);
        break;
    case CLASS_ROGUE:
        *sb = 0;
        ZV(EQ_OFFSET(EQ_Character, Skills) + 1 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 7 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 16 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 20 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 22 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 34 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 36 * 2);
        ZV(EQ_OFFSET(EQ_Character, Skills) + 37 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 6 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 8 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 17 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 29 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 71 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 35 * 2);
        ZV(EQ_OFFSET(EQ_Character, Skills) + 39 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 42 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 48 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 51 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 56 * 2); ZV(EQ_OFFSET(EQ_Character, Skills) + 62 * 2);
        break;
    case CLASS_SHAMAN:
        *sb = 0;
        Skills[SKILL_2H_BLUNT] = 0; Skills[SKILL_ABJURATION] = 0; Skills[SKILL_ALTERATION] = 0; Skills[SKILL_CHANNELING] = 0; Skills[SKILL_CONJURATION] = 0; Skills[SKILL_DIVINATION] = 0; Skills[SKILL_EVOCATION] = 0;
        Skills[SKILL_MEDITATE] = 0; Skills[SKILL_PIERCING] = 0; Skills[SKILL_SPECIALIZE_ABJURE] = 0; Skills[SKILL_SPECIALIZE_ALTERATION] = 0; Skills[SKILL_SPECIALIZE_CONJURATION] = 0; Skills[SKILL_SPECIALIZE_DIVINATION] = 0; Skills[SKILL_SPECIALIZE_EVOCATION] = 0;
        Skills[SKILL_ALCHEMY] = 0;
        break;
    case CLASS_NECROMANCER:
    case CLASS_WIZARD:
    case CLASS_MAGICIAN:
    case CLASS_ENCHANTER:
        Skills[SKILL_ABJURATION] = 0; Skills[SKILL_ALTERATION] = 0; Skills[SKILL_CHANNELING] = 0; Skills[SKILL_CONJURATION] = 0; Skills[SKILL_DIVINATION] = 0; Skills[SKILL_EVOCATION] = 0; Skills[SKILL_MEDITATE] = 0;
        Skills[SKILL_PIERCING] = 0; Skills[SKILL_SPECIALIZE_ABJURE] = 0; Skills[SKILL_SPECIALIZE_ALTERATION] = 0; Skills[SKILL_THROWING] = 0;
        *sb = 0;
        Skills[SKILL_SPECIALIZE_CONJURATION] = 0; Skills[SKILL_SPECIALIZE_DIVINATION] = 0; Skills[SKILL_SPECIALIZE_EVOCATION] = 0; Skills[SKILL_RESEARCH] = 0; Skills[SKILL_2H_BLUNT] = 0;
        break;
    case CLASS_BEASTLORD:
        Skills[SKILL_ABJURATION] = 0; Skills[SKILL_ALTERATION] = 0; Skills[SKILL_CHANNELING] = 0; Skills[SKILL_CONJURATION] = 0; Skills[SKILL_DIVINATION] = 0; Skills[SKILL_EVOCATION] = 0; Skills[SKILL_MEDITATE] = 0;
        Skills[SKILL_PIERCING] = 0;
        *sb = 0;
        Skills[SKILL_2H_BLUNT] = 0; Skills[SKILL_DUAL_WIELD] = 0; Skills[SKILL_KICK] = 0; Skills[SKILL_RIPOSTE] = 0; Skills[SKILL_THROWING] = 0; Skills[SKILL_BLOCK] = 0; Skills[SKILL_DODGE] = 0;
    }

    int i = 0;
    SkillManager **dict = SkillDict;
    do {
        if (*sb == 0 && dict[i]->MinLevel[classId] > 1)
            *sb = 0xfe;
        sb++;
        i++;
    } while ((int)(dict + i) < (int)(SkillDict + 100));
}
