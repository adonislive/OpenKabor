
// 0x004b7a5d AltAdvManager_CalculateNimbleEvasionChance
// MMOBUGS's list, Mac (__ZN13AltAdvManager28CalculateNimbleEvasionChanceEP5EQ_PC) and PPC name it; ours was CheckHidingSkillBonus.
// It rolls a chance of 20 per rank of AA 0xCD, Nimble Evasion. Caller: EQ_Character::UseSkill 0x004bdf2f.
// stdcall, 1 stack param (character), RET 4
// MOV ECX,[ESP+4] loads character as this for GetAbility calls
// Calls EQ_Character_GetAbility (0x004c3fb0) thiscall, 1 stack param
// Calls RandNbr (0x004f3662) cdecl, 0 params
// Returns bool (SETL AL)

#include "EQ_Character.h"

#include "EQMisc.h"

#include "AltAdvManager.h"
int AltAdvManager::CalculateNimbleEvasionChance(EQ_Character* character)   // 0x004b7a5d
{
    int hidingSkillBonus = 0;
    int abilityValue = character->GetAbility(0xcd); // 0x004c3fb0
    if (abilityValue != 0) {
        hidingSkillBonus = character->GetAbility(0xcd) * 20; // 0x004c3fb0
    }
    int roll = RandNbr();
    return (roll % 100 + 1) < hidingSkillBonus;
}
