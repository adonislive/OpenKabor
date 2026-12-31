#include "EQ_Equipment.h"
#include <math.h>  // floor (the real C runtime header)
// 0x004bdbab EQ_Character_AntiTwinkAdj
// thiscall (this=ESI), RET 12: equipment, statValue, skillId


#include "EQ_Character.h"

int EQ_Character::AntiTwinkAdj(EQ_Equipment* equipment, int statValue, int skillId)
{
    if (SpawnInfo == 0 || equipment == 0)
        return statValue;
    if (statValue == 0)
        return 0;

    int result = statValue;
    if (equipment->RecLevel != 0 && Level < equipment->RecLevel) {
        int lvl = Level;
        if (equipment == 0)
            lvl = 1;
        double num = lvl;
        int rl = equipment->RecLevel;
        if (equipment == 0)
            rl = 1;
        double ratio = num / rl;
        if (equipment == 0)
            ratio = 1;
        double sv = statValue;
        result = (int)floor(sv * ratio + 0.5);  // 0x005c75d2; 0x005e86c8
        if (result < 1)
            result = 1;
        goto done;
    }
    {
        if (equipment->RecSkill == 0)
            goto done;
        if (Skill(skillId) >= equipment->RecSkill)
            goto done;
        int v = Skills[skillId];
        if (v < 1)
            v = 1;
        double sv = statValue;
        double ratio = (double)v / equipment->RecSkill;
        result = (int)floor(sv * ratio + 0.5);  // 0x005c75d2; 0x005e86c8
        if (result < 1)
            result = 1;
    }
done:
    return result;
}
