extern "C" const double g_0x005e7950;   // 0x005e7950 (the one definition: EQ_Main_data.cpp)
// 0x004b9b96 EQ_Character_compute_tohit
// Twin: 0x004b9d19 compute_defense (same class, same float structure)


#include "EQ_PC.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"

extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE (cdecl) -- own pick-any copy
// 0x004b9b96

// Mac, PPC and MMOBUGS's list take unsigned char (__ZN12EQ_Character13compute_tohitEh). int is kept on purpose: with unsigned
// char this function's own code changes (182 bytes; 0 of 4).
short EQ_Character::compute_tohit(int skillId)
{
    if (this == 0) {
        EQTRACE("Unable to compute_tohit because PC or NPC is NULL!!");   // 0x00402314; 0x006065e0
        return 0;
    }

    int total = Skill(SKILL_OFFENSE) + 7;
    if (IHaveSkill(skillId)) {   // 0x004bfff5
        total += Skill((unsigned char)skillId);
    }

    EQPlayer* skillsData = SpawnInfo;
    if ((char)(skillsData)->Type == 0) {
        double dHalf = (double)(((EQ_PC*)this)->Drunkness / 2);
        if (dHalf > 20.0) {
            double factor = (110.0 - dHalf) * g_0x005e7950;
            if (factor > 1.0) factor = 1.0;
            total = (short)((double)total * factor);
        } else {
            if (skillsData != 0 && (int)(skillsData)->ActorInfo != 0
                && skillsData->ActorInfo->IsBerserk != 0) {
                total += ((unsigned char)(char)Level << 1) / 5;
            }
        }
    }

    if (total < 1) total = 1;
    return (short)total;
}
