#include "SkillManager.h"
#include "StringTable.h"   // the constants this file now names
// 0x004bd4f5 EQ_Character_InitInnates
// thiscall member fn, RET 8 (race + classId stack params)
// rep stosd fill (0x00ff00ff x 0xc + trailing word) -> global if/else -> switch(race) -> switch(classId)


#include "EQ_Character.h"


void EQ_Character::InitInnates(unsigned short race, unsigned short classId)
{
    short *innates = Innates;
    for (int i = 0; i < 25; i++)
        innates[i] = 0xff;

    if (race == RACE_IKSAR || Race == RACE_IKSAR) {
        SkillDict[21]->nName = STR_TAIL_RAKE;
        SkillDict[21]->ImageIndex = 0x6c;
        SkillDict[21]->ImageIndex2 = 0x6d;
    } else {
        SkillDict[21]->nName = STR_DRAGON_PUNCH;
        SkillDict[21]->ImageIndex = 0x8a;
        SkillDict[21]->ImageIndex2 = 0x8b;
    }

    switch (race) {
    case RACE_HUMAN: case RACE_FREEPORT_GUARDS: case RACE_HUMAN_BEGGAR: case RACE_HIGHPASS_CITIZEN: case RACE_QEYNOS_CITIZEN:
        break;
    case RACE_BARBARIAN: case RACE_HALAS_CITIZEN:
        Innates[11] = 0;
        break;
    case RACE_ERUDITE: case RACE_ERUDITE_CITIZEN:
        Innates[8] = 0;
        break;
    case RACE_HIGH_ELF: case RACE_FELGUARD:
        Innates[6] = 0; Innates[8] = 0;
        break;
    case RACE_FROGLOK_GHOUL: case RACE_GHOST: case RACE_GHOUL: case RACE_SKELETON: case RACE_VAMPIRE:
    case RACE_WILL_O_WISP: case RACE_ZOMBIE: case RACE_SPECTRE: case RACE_GHOST_DWARF: case RACE_ERUDITE_GHOST:
    case RACE_DRAGON_SKELETON: case RACE_INNORUUK:
        Innates[13] = 0;
        break;
    case RACE_WOOD_ELF: case RACE_FAYGUARD:
        Innates[6] = 0;
        if ((char)Level == 1) { Skills[SKILL_FORAGE] = (short)GetInherentRacialSkillLevel(SKILL_FORAGE, race); Skills[SKILL_HIDE] = (short)GetInherentRacialSkillLevel(SKILL_HIDE, race); }   // 0x004b9fac
        break;
    case RACE_DARK_ELF: case RACE_NERIAK_CITIZEN: case RACE_ELF_VAMPIRE:
        Innates[13] = 0;
        if ((char)Level == 1) { Skills[SKILL_HIDE] = (short)GetInherentRacialSkillLevel(SKILL_HIDE, race); }   // 0x004b9fac
        break;
    case RACE_DWARF: case RACE_KALADIM_CITIZEN:
        Innates[6] = 0;
        if ((char)Level == 1) { Skills[SKILL_SENSE_HEADING] = (short)GetInherentRacialSkillLevel(SKILL_SENSE_HEADING, race); }   // 0x004b9fac
        break;
    case RACE_TROLL: case RACE_GROBB_CITIZEN:
        Innates[10] = 0; Innates[11] = 0; Innates[6] = 0;
        break;
    case RACE_OGRE: case RACE_OGGOK_CITIZEN:
        Innates[6] = 0; Innates[11] = 0; Innates[9] = 0; Innates[2] = 0;
        break;
    case RACE_HALFLING: case RACE_RIVERVALE_CITIZEN:
        Innates[6] = 0;
        if ((char)Level == 1) { Skills[SKILL_SNEAK] = (short)GetInherentRacialSkillLevel(SKILL_SNEAK, race); Skills[SKILL_HIDE] = (short)GetInherentRacialSkillLevel(SKILL_HIDE, race); }   // 0x004b9fac
        break;
    case RACE_GNOME:
        Innates[6] = 0; Innates[8] = 0;
        if ((char)Level == 1) { Skills[SKILL_TINKERING] = (short)GetInherentRacialSkillLevel(SKILL_TINKERING, race); }   // 0x004b9fac
        break;
    case RACE_IKSAR:
        Innates[10] = 0; Innates[6] = 0;
        if ((char)Level == 1) { Skills[SKILL_SWIMMING] = (short)GetInherentRacialSkillLevel(SKILL_SWIMMING, race); Skills[SKILL_FORAGE] = (short)GetInherentRacialSkillLevel(SKILL_FORAGE, race); }   // 0x004b9fac
        break;
    case RACE_VAH_SHIR:
        Innates[6] = 0;
        if ((char)Level == 1) { Skills[SKILL_SNEAK] = (short)GetInherentRacialSkillLevel(SKILL_SNEAK, race); Skills[SKILL_SAFE_FALL] = (short)GetInherentRacialSkillLevel(SKILL_SAFE_FALL, race); }   // 0x004b9fac
        break;
    case 0x14a:
        Innates[6] = 0; Innates[10] = 0;
        if ((char)Level == 1) { Skills[SKILL_SWIMMING] = (short)GetInherentRacialSkillLevel(SKILL_SWIMMING, race); }   // 0x004b9fac
        break;
    case RACE_HALF_ELF:
        Innates[6] = 0;
        break;
    default:
        Innates[6] = 0;
        break;
    }

    switch (classId) {
    case CLASS_PALADIN: Innates[7] = 0; break;
    case CLASS_RANGER: Innates[1] = 0; break;
    case CLASS_SHADOWKNIGHT: Innates[5] = 0; break;
    case CLASS_DRUID: Innates[4] = 0; break;
    case CLASS_MONK: Innates[12] = 0; Innates[1] = 0; break;
    case CLASS_ROGUE: Innates[12] = 0; break;
    }
}
