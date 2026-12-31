#include "CSkillsSelectWnd.h"
#include "CActionsWnd.h"

// 0x00403759 CActionsWnd_CombatPageDeactivate
// Our descriptive name: CloseSkillsSelectForCombatPage. It deactivates the skills window and sets SelectedSkill = -1. CombatPageDeactivate is MMOBUGS's name (EQClasses.cpp).

int CActionsWnd::CombatPageDeactivate()   // 0x00403759
{
    g_pSkillsSelectWnd->Deactivate();
    SelectedSkill = -1;
    return 0;
}
