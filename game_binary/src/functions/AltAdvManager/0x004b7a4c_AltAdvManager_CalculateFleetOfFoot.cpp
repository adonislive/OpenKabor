#include "CSkillsSelectWnd.h"
// 0x004b7a4c AltAdvManager_CalculateFleetOfFoot
// MMOBUGS's list, Mac (__ZN13AltAdvManager20CalculateFleetOfFootEP5EQ_PC) and PPC name it; ours was GetRunSpeedAbilityLevel. It
// returns the rank of AA 0xD3, Fleet of Foot, the run-speed AA. Caller: CEverQuest::ProcessControls 0x0053f337.
#include "EQ_Character.h"
#include "AltAdvManager.h"
int AltAdvManager::CalculateFleetOfFoot(EQ_Character* charInfo)   // 0x004b7a4c
{
    return charInfo->GetAbility(0xd3); // 0x004c3fb0
}
