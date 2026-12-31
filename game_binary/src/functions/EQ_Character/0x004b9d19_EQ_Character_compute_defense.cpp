extern "C" const double g_0x005e7950;   // 0x005e7950 (the one definition: EQ_Main_data.cpp)
// 0x004b9d19 EQ_Character_compute_defense


#include "EQ_PC.h"
#include "EQPlayer.h"

extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE (cdecl) -- own pick-any copy

short EQ_Character::compute_defense()
{
    if (this == 0) {
        EQTRACE("Unable to compute_tohit because PC or NPC is NULL!!");   // 0x00402314; 0x006065e0
        return 0;
    }

    short skill = (short)Skill(SKILL_DEFENSE);
    if (skill < 0) skill = 0;

    short agi = defense_agility_bonus();
    short total = agi + skill * 0x190 / 0xe1;

    if ((char)SpawnInfo->Type == 0) {
        double dHalf = (double)(((EQ_PC*)this)->Drunkness / 2);
        if (dHalf > 20.0) {
            double factor = (110.0 - dHalf) * g_0x005e7950;
            if (factor > 1.0) factor = 1.0;
            total = (int)((double)total * factor);
        }
    }

    if (total < 1) total = 1;
    return total;
}
