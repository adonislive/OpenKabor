
// 0x004b80f0 AltAdvManager_CheckCharacterMeetsAbilityLevelRequirement
// MMOBUGS's list has MeetsPoPLevelReqs(EQ_PC*, int, int) here (EQClasses.cpp:3820); Mac and PPC have no name for it. Ours stays:
// the body only compares the character's level with GetAALevelNeeded 0x004b805e, nothing about PoP. Caller: CanTrainAbility 0x004b812a.
// thiscall, ECX=this, 3 stack params (character, abilityId, abilityValue), RET 0xC

#include "EQ_PC.h"   // the real class

#include "AltAdvManager.h"
#include "EQPlayer.h"
int AltAdvManager::CheckCharacterMeetsAbilityLevelRequirement(EQ_PC* character, int abilityId, int abilityValue)   // 0x004b80f0
{
    EQPlayer* ptr = character->SpawnInfo;
    if (ptr != 0) {
        if ((int)ptr->ActorInfo != 0) {
            int requiredLevel = GetAALevelNeeded(character, abilityId);   // 0x004b805e (a member call on this)
            int charLevel = character->Level;
            return charLevel >= requiredLevel;
        }
    }
    return 0;
}
