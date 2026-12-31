// 0x004f08ed setskill
// EQ::setskill (EQ_PC.cpp) __cdecl
// Separate `int limit` (address-taken local; VC6 reuses the dead param slot [ebp+8]).
// ushort arg = inlined (unsigned short)skillId CSE-temp -> 16-bit spill (mov word [ebp-4],ax).
// Hot path wrapped in if(skillValue>=0) so the cold 0xfe-store goes to the tail (shared return).
// value cap computed first (separate stmt) -> INC EDI in-place. Comparisons written X>limit
// to match c2.dll CMP operand order (CMP X,limit; JLE).

#include "EQ_PC.h"
extern "C" int GetMaxSkill(EQ_PC* player, unsigned short skillId);            // 0x004ef9e6
extern "C" void GetKunarkThreshold(EQ_PC* player, unsigned short skillId, int* out); // 0x004d074f
#include "SkillManager.h"

// 0x004f08ed
int setskill(EQ_PC* player, unsigned char skillId, short skillMultiplier)
{
    int limit = GetMaxSkill(player, (unsigned short)skillId);   // 0x004ef9e6
    unsigned int skillIdUInt = (unsigned int)skillId;
    int skillValue = (unsigned int)player->Level
                   - (unsigned int)SkillDict[skillIdUInt]->MinLevel[player->Class];
    if ((player->Expansions & 0x1f) != 0) {
        GetKunarkThreshold(player, (unsigned short)skillId, &limit);   // 0x004d074f
    }
    if (skillValue >= 0) {
        int value = (unsigned int)SkillDict[skillIdUInt]->MinLevel[player->Class];
        value += (skillValue + 1) * (int)skillMultiplier;
        if (value > limit) {
            value = limit;
        }
        short* skillEntryPtr = &player->Skills[skillIdUInt];
        *skillEntryPtr = (short)value;
        if (skillId >= 0x13) {
            int v;
            if ((skillId <= 0x14) || (skillId == SKILL_DUAL_WIELD) || (skillId == SKILL_PARRY)) {
                v = ((unsigned int)player->Level + 1) * 5;
            }
            else {
                if (skillId != SKILL_RIPOSTE) goto LAB_004f09bf;
                v = (unsigned int)player->Level * 3 + 10;
            }
            if (v > limit) {
                v = limit;
            }
            *skillEntryPtr = (short)v;
        }
LAB_004f09bf:
        if ((int)*skillEntryPtr > limit) {
            *skillEntryPtr = (short)limit;
        }
        return 1;
    }
    player->Skills[skillIdUInt] = 0xfe;
    return 1;
}
