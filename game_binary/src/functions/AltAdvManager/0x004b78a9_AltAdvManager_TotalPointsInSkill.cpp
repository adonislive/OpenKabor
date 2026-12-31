#include "EQ_PC.h"

// 0x004b78a9 AltAdvManager_TotalPointsInSkill
// Fix: if(hasAbility) { loop } for far JE branch layout

#include "AltAdvManager.h"
int AltAdvManager::TotalPointsInSkill(int maxRank, int abilityId)   // 0x004b78a9
{
    EQ_PC* character = g_pCharInfo;
    if (character == 0)
        return 0;
    if (maxRank < 1)
        return 0;
    int classId = character->Class;
    if (AbilitiesByClass(classId, abilityId)) { // 0x004b8231
        int total = 0;
        for (int i = 0; i < maxRank; i++) {
            total += GetNextAbilityCost(i, abilityId); // 0x004b7802
        }
        return total;
    }
    return 0;
}
