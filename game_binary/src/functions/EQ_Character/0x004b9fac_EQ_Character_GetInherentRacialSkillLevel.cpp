// 0x004b9fac EQ_Character_GetInherentRacialSkillLevel
// Our code's name. PPC (HasInnateSkill__12EQ_CharacterFUci) and MMOBUGS's list (EQClasses.cpp:3907) call it HasInnateSkill; ours
// stays, since it says what that drops: it returns the skill level the race has by nature (e.g. 0x32), not a yes or no.
// __thiscall, 2 stack params (skillId byte, raceId/unused), ECX=this, RET 8
// case 4 and case 0xb both have parallel "else if(0x1d)" -> tail-merge shares the JZ

#include "EQ_Character.h"

short EQ_Character::GetInherentRacialSkillLevel(int skillId, int word)   // 0x004b9fac
{
    unsigned char skillLevel = 0;
    if ((unsigned char)skillId >= 100)
        return 0;

    switch ((unsigned short)Race) {   // (unsigned short) on purpose (measured): plain Race (short) changes the code -- the race id is zero-extended
    case RACE_WOOD_ELF:
    case RACE_FAYGUARD:
        if ((unsigned char)skillId == SKILL_FORAGE) skillLevel = 0x32;
        else if ((unsigned char)skillId == SKILL_HIDE) skillLevel = 0x32;
        break;
    case RACE_HALFLING:
    case RACE_RIVERVALE_CITIZEN:
        if ((unsigned char)skillId == SKILL_SNEAK) skillLevel = 0x32;
        else if ((unsigned char)skillId == SKILL_HIDE) skillLevel = 0x32;
        break;
    case RACE_DARK_ELF:
    case RACE_NERIAK_CITIZEN:
    case RACE_ELF_VAMPIRE:
        if ((unsigned char)skillId == SKILL_HIDE) skillLevel = 0x32;
        break;
    case RACE_DWARF:
    case RACE_KALADIM_CITIZEN:
        if ((unsigned char)skillId == SKILL_SENSE_HEADING) skillLevel = 0x32;
        break;
    case RACE_GNOME:
        if ((unsigned char)skillId == SKILL_TINKERING) skillLevel = 0x32;
        break;
    case RACE_IKSAR:
        if ((unsigned char)skillId == SKILL_FORAGE) skillLevel = 0x32;
        else if ((unsigned char)skillId == SKILL_SWIMMING) skillLevel = 100;
        break;
    case RACE_VAH_SHIR:
        if ((unsigned char)skillId == SKILL_SAFE_FALL) skillLevel = 0x32;
        else if ((unsigned char)skillId == SKILL_SNEAK) skillLevel = 0x32;
        break;
    }
    return skillLevel;
}
