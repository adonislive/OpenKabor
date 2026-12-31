
#include "EQ_Character.h"
#include "EQ_PC.h"
#include "AltAdvEntry.h"
#include "AltAdvManager.h"
// 0x004b805e AltAdvManager_GetAALevelNeeded
// MMOBUGS's list, Mac (__ZN13AltAdvManager16GetAALevelNeededEP5EQ_PCs) and PPC name it, the same signature; ours was
// GetAbilityRequiredLevel. An AltAdvManager member: this = the manager, whose ability table it reads.

int AltAdvManager::GetAALevelNeeded(EQ_PC* character, short abilityId)   // 0x004b805e
{
    AltAdvEntry* abilityData = Abilities[abilityId];
    int requiredLevel = abilityData->MinLevel;
    int currentRank = character->GetAbility((int)abilityId); // 0x004c3fb0
    abilityData = Abilities[abilityId];
    int levelValue = abilityData->LevelPerRank;

    if (levelValue != 0) {
        requiredLevel += levelValue * currentRank;
        if (currentRank == abilityData->MaxRank) {
            requiredLevel -= levelValue;
        }
    } else {
        short inc = abilityData->RanksPerLevel;
        if (inc != 0) {
            levelValue = abilityData->MinLevel;
            int levelIncrement = (int)inc;
            int levelStep = (character->Level - levelValue + 1) * levelIncrement;
            if (currentRank >= levelStep) {
                requiredLevel = levelStep / levelIncrement + levelValue;
                if (currentRank == abilityData->MaxRank) {
                    requiredLevel--;
                }
            } else {
                requiredLevel = currentRank / levelIncrement + levelValue;
                if (currentRank / levelIncrement + levelValue <= 0x3D)
                    requiredLevel = 0x3D;
            }
        }
    }

    if (requiredLevel < abilityData->MinLevel)
        requiredLevel = abilityData->MinLevel;

    return requiredLevel;
}
