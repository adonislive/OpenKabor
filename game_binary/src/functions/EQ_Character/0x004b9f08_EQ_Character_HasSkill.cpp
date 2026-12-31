// 0x004b9f08 EQ_Character_HasSkill
// Main path in if-body, swap operand order with eff >= req

#include "EQ_PC.h"
#include "EQPlayer.h"
#include "SkillManager.h"
// 0x004b9f08

// Mac, PPC and MMOBUGS's list take unsigned char (__ZN12EQ_Character8HasSkillEh). int is kept on purpose: with unsigned char
// this function's own code changes (107 bytes; 0 of 4).
short EQ_Character::HasSkill(int skillId)
{
    if ((unsigned char)skillId >= 100)
        return 0;

    EQPlayer* spawn_v = SpawnInfo;
    unsigned char lvl_byte = Level;
    int effectiveLevel = lvl_byte;
    if (spawn_v != 0 && (char)(spawn_v)->Type == 0) {
        unsigned char qsl = ((EQ_PC*)this)->HighestLevel;
        if (lvl_byte < qsl) {
            effectiveLevel = (int)lvl_byte + 2;
            if ((int)qsl < effectiveLevel)
                effectiveLevel = (int)qsl;
        }
    }

    int result = GetInherentRacialSkillLevel(skillId, (unsigned short)Race);   // 0x004b9fac; (unsigned short) on purpose (measured): plain Race (short) changes the code -- the race id is zero-extended
    short skillValue = (short)(unsigned short)Skills[(unsigned char)skillId];
    if (skillValue >= 0xfe)
        return (short)result;

    int classId = Class;
    SkillManager* dict = SkillDict[(unsigned char)skillId];
    if (dict->SkillCapsPre50[classId] == 0)
        return (short)result;
    int reqLevel = dict->MinLevel[classId];
    if (effectiveLevel >= reqLevel) {
        if (skillValue < 1) return 1;
        return skillValue;
    }
    if (skillValue >= 1)
        return (short)result;
    return 0;
}
