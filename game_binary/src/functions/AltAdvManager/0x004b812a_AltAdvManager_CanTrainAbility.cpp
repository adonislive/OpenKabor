#include "EQ_Character.h"
// 0x004b812a AltAdvManager_CanTrainAbility


#include "AltAdvEntry.h"
#include "AltAdvManager.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
int AltAdvManager::CanTrainAbility(EQ_PC* character, int abilityId)   // 0x004b812a
{
    if (abilityId >= 0 && abilityId <= 0xe3 && character != 0 &&
        character->SpawnInfo != 0 &&
        (int)character->SpawnInfo->ActorInfo != 0 &&
        (unsigned int)((EQ_Character*)character)->GetAbility(abilityId) != // 0x004c3fb0
            Abilities[abilityId]->MaxRank)
    {
        int cost = GetNextAbilityCost( // 0x004b7802
            ((EQ_Character*)character)->GetAbility(abilityId), abilityId); // 0x004c3fb0
        if (character->AlternateAdvancementUnspent >= cost) {
            AltAdvEntry* entry = Abilities[abilityId];
            if (entry->Type >= 4) {
                if ((character->Expansions & 0x18) == 0) goto fail;
                if (entry->Enabled == 0) goto fail;
                if (AbilitiesByClass(character->Class, abilityId) == 0) goto fail; // 0x004b8231
                if (CheckCharacterMeetsAbilityLevelRequirement(character, abilityId, // 0x004b80f0
                        ((EQ_Character*)character)->GetAbility(abilityId)) == 0) goto fail; // 0x004c3fb0
            } else {
                if (entry->Enabled == 0) goto fail;
                if (AbilitiesByClass(character->Class, abilityId) == 0) goto fail; // 0x004b8231
                if ((int)character->Level <
                        GetAALevelNeeded(character, abilityId)) goto fail; // 0x004b805e
            }
            if (AltSkillReqs(character, abilityId)) // 0x004b7e8a
                return 1;
        }
    }
fail:
    return 0;
}
