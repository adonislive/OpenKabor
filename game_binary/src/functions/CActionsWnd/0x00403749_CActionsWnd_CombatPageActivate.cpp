#include "CSkillsSelectWnd.h"
#include "CActionsWnd.h"
// 0x00403749 CActionsWnd_CombatPageActivate
// Our descriptive name: SetSkillTypesForCombatPage. It calls CSkillsSelectWnd::SetTypesToDisplay(2) 0x004325c0: only the timed skills. CombatPageActivate is MMOBUGS's name (EQClasses.cpp).
// 0x00403749
int CActionsWnd::CombatPageActivate()   // 0x00403749
{
    g_pSkillsSelectWnd->SetTypesToDisplay(2); // 0x004325c0
    return 0;
}
