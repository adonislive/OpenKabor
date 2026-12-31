#include "CSkillsSelectWnd.h"
#include "CActionsWnd.h"

// 0x00403590 CActionsWnd_AbilitiesPageDeactivate
// Our descriptive name: CloseSkillsSelectForAbilitiesPage. It deactivates the skills window and sets SelectedAbility = -1. AbilitiesPageDeactivate is MMOBUGS's name (EQClasses.cpp).
int CActionsWnd::AbilitiesPageDeactivate() {   // 0x00403590
    g_pSkillsSelectWnd->Deactivate(); SelectedAbility = -1; return 0;   // slot 34
}
